// Visualization Manager - Handles all chart rendering and updates
class VisualizationManager {
    constructor() {
        this.charts = {};
        this.initializeCharts();
    }

    initializeCharts() {
        const commonOptions = {
            responsive: true,
            maintainAspectRatio: false,
            plugins: {
                legend: {
                    labels: {
                        color: '#f1f5f9'
                    }
                }
            },
            scales: {
                x: {
                    ticks: { color: '#94a3b8' },
                    grid: { color: '#475569' }
                },
                y: {
                    ticks: { color: '#94a3b8' },
                    grid: { color: '#475569' }
                }
            }
        };

        // Price Chart
        this.charts.price = new Chart(
            document.getElementById('priceChart'),
            {
                type: 'line',
                data: {
                    labels: [],
                    datasets: [
                        {
                            label: 'Price',
                            data: [],
                            borderColor: '#3b82f6',
                            backgroundColor: 'rgba(59, 130, 246, 0.1)',
                            tension: 0.1,
                            borderWidth: 2,
                            pointRadius: 0
                        },
                        {
                            label: 'Moving Average',
                            data: [],
                            borderColor: '#f59e0b',
                            backgroundColor: 'transparent',
                            tension: 0.1,
                            borderWidth: 2,
                            borderDash: [5, 5],
                            pointRadius: 0
                        }
                    ]
                },
                options: {
                    ...commonOptions,
                    plugins: {
                        ...commonOptions.plugins,
                        tooltip: {
                            mode: 'index',
                            intersect: false
                        }
                    }
                }
            }
        );

        // Microstructure Chart
        this.charts.micro = new Chart(
            document.getElementById('microChart'),
            {
                type: 'line',
                data: {
                    labels: [],
                    datasets: [
                        {
                            label: 'Volatility Burst',
                            data: [],
                            borderColor: '#ef4444',
                            backgroundColor: 'rgba(239, 68, 68, 0.1)',
                            tension: 0.1,
                            borderWidth: 2,
                            pointRadius: 0
                        },
                        {
                            label: 'Liquidity',
                            data: [],
                            borderColor: '#10b981',
                            backgroundColor: 'rgba(16, 185, 129, 0.1)',
                            tension: 0.1,
                            borderWidth: 2,
                            pointRadius: 0
                        },
                        {
                            label: 'Slippage Risk',
                            data: [],
                            borderColor: '#f59e0b',
                            backgroundColor: 'rgba(245, 158, 11, 0.1)',
                            tension: 0.1,
                            borderWidth: 2,
                            pointRadius: 0
                        }
                    ]
                },
                options: {
                    ...commonOptions,
                    scales: {
                        ...commonOptions.scales,
                        y: {
                            ...commonOptions.scales.y,
                            min: 0,
                            max: 1
                        }
                    }
                }
            }
        );

        // Equity Chart
        this.charts.equity = new Chart(
            document.getElementById('equityChart'),
            {
                type: 'line',
                data: {
                    labels: [],
                    datasets: [
                        {
                            label: 'Total Equity',
                            data: [],
                            borderColor: '#10b981',
                            backgroundColor: 'rgba(16, 185, 129, 0.2)',
                            tension: 0.1,
                            borderWidth: 3,
                            fill: true,
                            pointRadius: 0
                        }
                    ]
                },
                options: {
                    ...commonOptions,
                    plugins: {
                        ...commonOptions.plugins,
                        tooltip: {
                            callbacks: {
                                label: function(context) {
                                    return 'Equity: $' + context.parsed.y.toFixed(2);
                                }
                            }
                        }
                    }
                }
            }
        );
    }

    updateCharts(result) {
        const { candle, signal, microSnapshot, metrics } = result;
        
        const timeLabel = candle.timestamp.toLocaleTimeString();
        const maxPoints = 50;

        // Update Price Chart
        this.charts.price.data.labels.push(timeLabel);
        this.charts.price.data.datasets[0].data.push(candle.close);
        this.charts.price.data.datasets[1].data.push(signal.ma);
        
        if (this.charts.price.data.labels.length > maxPoints) {
            this.charts.price.data.labels.shift();
            this.charts.price.data.datasets[0].data.shift();
            this.charts.price.data.datasets[1].data.shift();
        }
        
        this.charts.price.update('none');

        // Update Microstructure Chart
        this.charts.micro.data.labels.push(timeLabel);
        this.charts.micro.data.datasets[0].data.push(microSnapshot.volatilityBurst);
        this.charts.micro.data.datasets[1].data.push(microSnapshot.liquidity);
        this.charts.micro.data.datasets[2].data.push(microSnapshot.slippageRisk);
        
        if (this.charts.micro.data.labels.length > maxPoints) {
            this.charts.micro.data.labels.shift();
            this.charts.micro.data.datasets[0].data.shift();
            this.charts.micro.data.datasets[1].data.shift();
            this.charts.micro.data.datasets[2].data.shift();
        }
        
        this.charts.micro.update('none');

        // Update Equity Chart
        this.charts.equity.data.labels.push(timeLabel);
        this.charts.equity.data.datasets[0].data.push(metrics.totalEquity);
        
        if (this.charts.equity.data.labels.length > maxPoints) {
            this.charts.equity.data.labels.shift();
            this.charts.equity.data.datasets[0].data.shift();
        }
        
        this.charts.equity.update('none');
    }

    updateStatsDisplay(result) {
        const { candle, signal, microSnapshot, policy, trade, metrics } = result;

        // Update current stats
        document.getElementById('currentPrice').textContent = '$' + candle.close.toFixed(2);
        document.getElementById('position').textContent = metrics.position.toFixed(1);
        document.getElementById('cash').textContent = '$' + metrics.cash.toFixed(0);
        
        // Always show PnL with proper coloring
        const pnlElement = document.getElementById('pnl');
        const totalPnL = metrics.totalPnL;
        pnlElement.textContent = (totalPnL >= 0 ? '+$' : '-$') + Math.abs(totalPnL).toFixed(2);
        pnlElement.className = 'stat-value ' + (totalPnL >= 0 ? 'positive' : totalPnL < 0 ? 'negative' : 'neutral');
        
        // Show realized PnL
        const realizedPnlElement = document.getElementById('realizedPnl');
        const realizedPnL = metrics.realizedPnL;
        realizedPnlElement.textContent = (realizedPnL >= 0 ? '+$' : '-$') + Math.abs(realizedPnL).toFixed(2);
        realizedPnlElement.className = 'stat-value ' + (realizedPnL >= 0 ? 'positive' : realizedPnL < 0 ? 'negative' : 'neutral');
        
        // Show unrealized PnL (profit/loss on current position)
        const unrealizedPnlElement = document.getElementById('unrealizedPnl');
        const unrealizedPnL = metrics.unrealizedPnL;
        unrealizedPnlElement.textContent = (unrealizedPnL >= 0 ? '+$' : '-$') + Math.abs(unrealizedPnL).toFixed(2);
        unrealizedPnlElement.className = 'stat-value ' + (unrealizedPnL >= 0 ? 'positive' : unrealizedPnL < 0 ? 'negative' : 'neutral');
        
        // Update equity
        const equityElement = document.getElementById('equity');
        equityElement.textContent = '$' + metrics.totalEquity.toFixed(0);
        
        // Color equity based on profit/loss vs starting capital
        const startingCapital = 100000;
        if (metrics.totalEquity > startingCapital) {
            equityElement.className = 'stat-value positive';
        } else if (metrics.totalEquity < startingCapital) {
            equityElement.className = 'stat-value negative';
        } else {
            equityElement.className = 'stat-value neutral';
        }

        // Update signal display
        const signalElement = document.getElementById('currentSignal');
        signalElement.textContent = signal.action.replace('_', ' ');
        signalElement.className = 'signal-value ' + signal.action.toLowerCase();
        
        if (signal.ma) {
            document.getElementById('movingAverage').textContent = '$' + signal.ma.toFixed(2);
            document.getElementById('deviation').textContent = (signal.deviation * 100).toFixed(2) + '%';
        }
        
        document.getElementById('strategyState').textContent = metrics.position > 0 ? 'In Position' : 'Not in Position';

        // Update microstructure bars
        this.updateProgressBar('vol', microSnapshot.volatilityBurst);
        this.updateProgressBar('liq', microSnapshot.liquidity);
        this.updateProgressBar('slip', microSnapshot.slippageRisk);

        // Update policy card
        const policyCard = document.getElementById('policyCard');
        policyCard.className = 'policy-card ' + policy.type;
        document.getElementById('policyName').textContent = policy.name;
        document.getElementById('policyDesc').textContent = policy.description;
        document.querySelector('.policy-icon').textContent = policy.icon;

        // Update policy stats
        document.getElementById('aggressiveCount').textContent = metrics.policyUsage?.aggressive || 0;
        document.getElementById('twapCount').textContent = metrics.policyUsage?.twap || 0;
        document.getElementById('abortCount').textContent = metrics.policyUsage?.abort || 0;

        // Update footer stats
        document.getElementById('totalTrades').textContent = metrics.totalTrades;
        document.getElementById('winTrades').textContent = metrics.winningTrades;
        document.getElementById('winRate').textContent = metrics.winRate.toFixed(1) + '%';
        document.getElementById('maxDrawdown').textContent = (metrics.drawdown * 100).toFixed(2) + '%';
        document.getElementById('sharpeRatio').textContent = metrics.sharpeRatio.toFixed(2);

        // Log activity
        if (trade) {
            this.logActivity(trade, candle, policy);
        } else if (signal.action !== 'HOLD' && policy.type === 'abort') {
            this.logActivity(null, candle, policy, signal.action);
        }
    }

    updateProgressBar(prefix, value) {
        const bar = document.getElementById(prefix + 'Bar');
        const text = document.getElementById(prefix + 'Text');
        bar.style.width = (value * 100) + '%';
        text.textContent = value.toFixed(2);
    }

    logActivity(trade, candle, policy, abortedAction = null) {
        const log = document.getElementById('activityLog');
        const logItem = document.createElement('div');
        
        const time = candle.timestamp.toLocaleTimeString();
        
        if (trade) {
            const type = trade.side === 'BUY' ? 'success' : 'warning';
            const pnlText = trade.pnl ? ` | PnL: ${trade.pnl >= 0 ? '+' : ''}$${trade.pnl.toFixed(2)}` : '';
            const message = `${trade.side} ${trade.qty} @ $${trade.price.toFixed(2)} using ${policy.name}${pnlText}`;
            
            logItem.className = 'log-item ' + type;
            logItem.innerHTML = `<span class="log-time">${time}</span><span class="log-message">${message}</span>`;
            
            // Console log for debugging
            console.log(`[TRADE] ${time} - ${message}`);
        } else if (abortedAction) {
            logItem.className = 'log-item error';
            logItem.innerHTML = `<span class="log-time">${time}</span><span class="log-message">${abortedAction} signal aborted due to hostile market conditions (${policy.name})</span>`;
            
            // Console log for debugging
            console.log(`[ABORT] ${time} - ${abortedAction} aborted by ${policy.name}`);
        }
        
        log.insertBefore(logItem, log.firstChild);
        
        // Limit log size
        while (log.children.length > 50) {
            log.removeChild(log.lastChild);
        }
    }

    reset() {
        // Clear all charts
        Object.values(this.charts).forEach(chart => {
            chart.data.labels = [];
            chart.data.datasets.forEach(dataset => {
                dataset.data = [];
            });
            chart.update();
        });

        // Reset displays
        document.getElementById('currentPrice').textContent = '$100.00';
        document.getElementById('position').textContent = '0.0';
        document.getElementById('cash').textContent = '$100,000';
        document.getElementById('realizedPnl').textContent = '$0.00';
        document.getElementById('realizedPnl').className = 'stat-value neutral';
        document.getElementById('unrealizedPnl').textContent = '$0.00';
        document.getElementById('unrealizedPnl').className = 'stat-value neutral';
        document.getElementById('pnl').textContent = '$0.00';
        document.getElementById('pnl').className = 'stat-value neutral';
        document.getElementById('equity').textContent = '$100,000';
        document.getElementById('equity').className = 'stat-value neutral';
        
        document.getElementById('currentSignal').textContent = 'HOLD';
        document.getElementById('currentSignal').className = 'signal-value hold';
        document.getElementById('movingAverage').textContent = '$100.00';
        document.getElementById('deviation').textContent = '0.00%';
        document.getElementById('strategyState').textContent = 'Not in Position';
        
        this.updateProgressBar('vol', 0.5);
        this.updateProgressBar('liq', 0.5);
        this.updateProgressBar('slip', 0.5);
        
        document.getElementById('aggressiveCount').textContent = '0';
        document.getElementById('twapCount').textContent = '0';
        document.getElementById('abortCount').textContent = '0';
        
        document.getElementById('totalTrades').textContent = '0';
        document.getElementById('winTrades').textContent = '0';
        document.getElementById('winRate').textContent = '0%';
        document.getElementById('maxDrawdown').textContent = '0.00%';
        document.getElementById('sharpeRatio').textContent = '0.00';
        
        // Clear activity log except first message
        const log = document.getElementById('activityLog');
        log.innerHTML = '<div class="log-item info"><span class="log-time">00:00:00</span><span class="log-message">System initialized with $100,000 capital</span></div>';
    }
}
