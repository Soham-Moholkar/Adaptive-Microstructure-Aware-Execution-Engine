// Market Data Generator - Simulates 1-minute candles with realistic price action
class MarketDataGenerator {
    constructor() {
        this.basePrice = 100.0;
        this.currentPrice = 100.0;
        this.timestamp = Date.now();
        this.volatility = 0.02; // 2% volatility
        this.trend = 0;
        this.meanReversionStrength = 0.1;
    }

    generateCandle() {
        // Mean reversion with random walk
        const deviation = this.currentPrice - this.basePrice;
        const meanReversionForce = -deviation * this.meanReversionStrength;
        
        // Random shock
        const shock = (Math.random() - 0.5) * this.volatility * this.basePrice;
        
        // Trend component (occasionally changes)
        if (Math.random() < 0.05) {
            this.trend = (Math.random() - 0.5) * 0.001 * this.basePrice;
        }
        
        // Calculate price movement
        const priceChange = meanReversionForce + shock + this.trend;
        
        // Generate OHLC
        const open = this.currentPrice;
        const close = this.currentPrice + priceChange;
        
        // High/Low with intra-bar volatility
        const intraVolatility = Math.abs(priceChange) * (1 + Math.random());
        const high = Math.max(open, close) + intraVolatility * Math.random();
        const low = Math.min(open, close) - intraVolatility * Math.random();
        
        // Volume (higher on bigger price moves)
        const baseVolume = 1000;
        const volumeMultiplier = 1 + Math.abs(priceChange / this.currentPrice) * 10;
        const volume = Math.floor(baseVolume * volumeMultiplier * (0.5 + Math.random()));
        
        this.currentPrice = close;
        this.timestamp += 60000; // 1 minute
        
        // Occasionally inject volatility spikes
        if (Math.random() < 0.02) {
            this.volatility = 0.05; // Spike to 5%
        } else if (this.volatility > 0.02) {
            this.volatility *= 0.9; // Decay back to normal
        }
        
        return {
            timestamp: new Date(this.timestamp),
            open: open,
            high: high,
            low: low,
            close: close,
            volume: volume
        };
    }

    generateInitialHistory(count = 50) {
        const history = [];
        for (let i = 0; i < count; i++) {
            history.push(this.generateCandle());
        }
        return history;
    }

    reset() {
        this.basePrice = 100.0;
        this.currentPrice = 100.0;
        this.timestamp = Date.now();
        this.volatility = 0.02;
        this.trend = 0;
    }
}

// Pre-generate sample data for faster loading
function generateSampleDataset() {
    const generator = new MarketDataGenerator();
    return generator.generateInitialHistory(300); // 5 hours of 1-minute data
}
