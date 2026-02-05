// Trading Engine - Implements the core trading logic
class TradingEngine {
    constructor() {
        this.reset();
    }

    reset() {
        // Portfolio state
        this.cash = 100000;
        this.position = 0;
        this.avgCost = 0;
        this.realizedPnL = 0;
        
        // Strategy state
        this.priceWindow = [];
        this.windowSize = 20;
        this.entryThreshold = 0.02;
        this.exitThreshold = 0.02;
        
        // Microstructure state
        this.recentCandles = [];
        this.maxRecentCandles = 50;
        
        // Risk management
        this.maxPosition = 100;
        this.maxDrawdown = 0.15;
        this.peakEquity = 100000;
        
        // Statistics
        this.trades = [];
        this.policyUsage = {
            aggressive: 0,
            twap: 0,
            abort: 0
        };
    }

    // Mean Reversion Strategy
    generateSignal(candle) {
        this.priceWindow.push(candle.close);
        
        if (this.priceWindow.length > this.windowSize) {
            this.priceWindow.shift();
        }
        
        if (this.priceWindow.length < this.windowSize) {
            return { action: 'HOLD', ma: null, deviation: 0 };
        }
        
        const ma = this.priceWindow.reduce((a, b) => a + b, 0) / this.priceWindow.length;
        const currentPrice = candle.close;
        const deviation = (currentPrice - ma) / ma;
        
        let action = 'HOLD';
        
        // Use actual position instead of inPosition flag to avoid desync
        const hasPosition = this.position > 0;
        
        if (!hasPosition && currentPrice < ma * (1 - this.entryThreshold)) {
            action = 'ENTER_LONG';
        } else if (hasPosition && currentPrice > ma * (1 + this.exitThreshold)) {
            action = 'EXIT_LONG';
        }
        
        return { action, ma, deviation };
    }

    // Microstructure Analysis
    analyzeMicrostructure(candle, orderQty) {
        this.recentCandles.push(candle);
        
        if (this.recentCandles.length > this.maxRecentCandles) {
            this.recentCandles.shift();
        }
        
        if (this.recentCandles.length < 5) {
            return {
                volatilityBurst: 0.5,
                liquidity: 0.5,
                slippageRisk: 0.5
            };
        }
        
        // Calculate volatility burst
        const recentRange = candle.high - candle.low;
        const avgRange = this.recentCandles.reduce((sum, c) => sum + (c.high - c.low), 0) / this.recentCandles.length;
        const volatilityBurst = Math.min(1.0, avgRange > 0 ? recentRange / avgRange : 0.5);
        
        // Calculate liquidity score
        const avgVolume = this.recentCandles.reduce((sum, c) => sum + c.volume, 0) / this.recentCandles.length;
        const liquidity = Math.min(1.0, avgVolume > 0 ? candle.volume / avgVolume : 0.5);
        
        // Calculate slippage risk
        const slippageRisk = Math.min(1.0, avgVolume > 0 ? orderQty / (avgVolume * 0.1) : 0.5);
        
        return {
            volatilityBurst,
            liquidity,
            slippageRisk
        };
    }

    // Execution Policy Router
    choosePolicy(microSnapshot) {
        const { volatilityBurst, liquidity, slippageRisk } = microSnapshot;
        
        // Thresholds
        const ABORT_VOLATILITY_THRESHOLD = 0.8;
        const ABORT_SLIPPAGE_THRESHOLD = 0.7;
        const TWAP_SLIPPAGE_THRESHOLD = 0.4;
        
        // Decision logic
        if (volatilityBurst > ABORT_VOLATILITY_THRESHOLD || slippageRisk > ABORT_SLIPPAGE_THRESHOLD) {
            this.policyUsage.abort++;
            return {
                name: 'Abort',
                icon: '🛑',
                description: 'Market conditions too hostile - trade aborted for capital protection',
                type: 'abort'
            };
        }
        
        if (slippageRisk > TWAP_SLIPPAGE_THRESHOLD) {
            this.policyUsage.twap++;
            return {
                name: 'TWAP Slice',
                icon: '⚡',
                description: 'Order sliced into 4 parts to minimize market impact',
                type: 'twap'
            };
        }
        
        this.policyUsage.aggressive++;
        return {
            name: 'Aggressive Market',
            icon: '🎯',
            description: 'Conditions are favorable for immediate execution',
            type: 'aggressive'
        };
    }

    // Execute Trade
    executeTrade(action, candle, policy) {
        if (action === 'HOLD' || policy.type === 'abort') {
            return null;
        }
        
        const orderQty = 10; // Default order size
        let fillPrice = candle.close;
        
        // Simulate slippage based on policy
        if (policy.type === 'aggressive') {
            // Small slippage
            fillPrice += (Math.random() - 0.5) * 0.02 * candle.close;
        } else if (policy.type === 'twap') {
            // Better average price due to slicing
            fillPrice -= 0.005 * candle.close; // Slight improvement
        }
        
        if (action === 'ENTER_LONG') {
            if (this.position + orderQty > this.maxPosition) {
                return null; // Risk limit
            }
            
            const cost = orderQty * fillPrice;
            if (cost > this.cash) {
                return null; // Insufficient cash
            }
            
            this.cash -= cost;
            
            if (this.position > 0) {
                this.avgCost = (this.avgCost * this.position + cost) / (this.position + orderQty);
            } else {
                this.avgCost = fillPrice;
            }
            
            this.position += orderQty;
            
            const trade = {
                timestamp: candle.timestamp,
                side: 'BUY',
                qty: orderQty,
                price: fillPrice,
                policy: policy.name
            };
            
            this.trades.push(trade);
            return trade;
            
        } else if (action === 'EXIT_LONG') {
            if (this.position <= 0) {
                return null;
            }
            
            const sellQty = Math.min(orderQty, this.position);
            const proceeds = sellQty * fillPrice;
            
            this.cash += proceeds;
            
            const pnlPerUnit = fillPrice - this.avgCost;
            this.realizedPnL += pnlPerUnit * sellQty;
            
            this.position -= sellQty;
            
            if (this.position === 0) {
                this.avgCost = 0;
            }
            
            const trade = {
                timestamp: candle.timestamp,
                side: 'SELL',
                qty: sellQty,
                price: fillPrice,
                policy: policy.name,
                pnl: pnlPerUnit * sellQty
            };
            
            this.trades.push(trade);
            return trade;
        }
        
        return null;
    }

    // Calculate portfolio metrics
    calculateMetrics(currentPrice) {
        const unrealizedPnL = this.position > 0 ? (currentPrice - this.avgCost) * this.position : 0;
        const totalEquity = this.cash + this.realizedPnL + unrealizedPnL;
        
        // Update peak equity
        if (totalEquity > this.peakEquity) {
            this.peakEquity = totalEquity;
        }
        
        // Calculate drawdown
        const drawdown = (this.peakEquity - totalEquity) / this.peakEquity;
        
        // Calculate trade statistics
        const winningTrades = this.trades.filter(t => t.pnl && t.pnl > 0).length;
        const totalTrades = this.trades.filter(t => t.side === 'SELL').length;
        const winRate = totalTrades > 0 ? (winningTrades / totalTrades) * 100 : 0;
        
        // Calculate Sharpe Ratio (simplified)
        const returns = this.trades.filter(t => t.pnl).map(t => t.pnl);
        let sharpeRatio = 0;
        if (returns.length > 1) {
            const avgReturn = returns.reduce((a, b) => a + b, 0) / returns.length;
            const variance = returns.reduce((sum, r) => sum + Math.pow(r - avgReturn, 2), 0) / returns.length;
            const stdDev = Math.sqrt(variance);
            sharpeRatio = stdDev > 0 ? (avgReturn / stdDev) * Math.sqrt(252) : 0;
        }
        
        return {
            cash: this.cash,
            position: this.position,
            unrealizedPnL,
            realizedPnL: this.realizedPnL,
            totalPnL: this.realizedPnL + unrealizedPnL,
            totalEquity,
            drawdown,
            totalTrades,
            winningTrades,
            winRate,
            sharpeRatio
        };
    }

    // Process one candle
    processCandle(candle) {
        // Generate strategy signal
        const signal = this.generateSignal(candle);
        
        // Analyze microstructure (even if not trading)
        const orderQty = 10;
        const microSnapshot = this.analyzeMicrostructure(candle, orderQty);
        
        // Choose execution policy (even if not trading, to show what it would choose)
        const policy = this.choosePolicy(microSnapshot);
        
        // Log signal generation
        if (signal.action !== 'HOLD') {
            console.log(`[SIGNAL] ${signal.action} at $${candle.close.toFixed(2)} | MA: $${signal.ma?.toFixed(2)} | Position: ${this.position} | Cash: $${this.cash.toFixed(0)}`);
        }
        
        // Execute trade ONLY if signal is not HOLD
        let trade = null;
        if (signal.action !== 'HOLD') {
            trade = this.executeTrade(signal.action, candle, policy);
            
            if (!trade && policy.type !== 'abort') {
                console.log(`[FAILED] Trade not executed - Position: ${this.position}, Cash: $${this.cash.toFixed(0)}`);
            }
        }
        
        // ALWAYS calculate metrics using current price (shows unrealized PnL)
        const metrics = this.calculateMetrics(candle.close);
        
        return {
            candle,
            signal,
            microSnapshot,
            policy,
            trade,
            metrics
        };
    }
}
