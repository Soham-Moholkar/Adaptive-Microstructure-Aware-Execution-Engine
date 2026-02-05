// Main Application Controller
class TradingSimulationApp {
    constructor() {
        this.marketDataGenerator = new MarketDataGenerator();
        this.tradingEngine = new TradingEngine();
        this.visualizationManager = new VisualizationManager();
        
        // Auto-trade: when true the engine will auto-start and run autonomously
        this.autoTrade = true;

        this.isRunning = false;
        this.isPaused = false;
        this.speed = 1; // 1x, 2x, 4x
        this.speedOptions = [1, 2, 4, 8];
        this.speedIndex = 0;
        this.interval = null;
        
        this.candleData = [];
        this.currentCandleIndex = 0;
        
        this.initializeEventListeners();
        this.loadInitialData();
        // Auto-start the simulation when Auto Trade is enabled
        if (this.autoTrade) {
            // small delay to ensure UI is ready
            setTimeout(() => this.start(), 200);
        }
    }

    initializeEventListeners() {
        document.getElementById('startBtn').addEventListener('click', () => this.start());
        document.getElementById('pauseBtn').addEventListener('click', () => this.pause());
        document.getElementById('resetBtn').addEventListener('click', () => this.reset());
        document.getElementById('speedBtn').addEventListener('click', () => this.toggleSpeed());
        const autoBtn = document.getElementById('autoTradeBtn');
        if (autoBtn) {
            autoBtn.addEventListener('click', () => this.toggleAutoTrade());
            // set initial appearance based on default
            autoBtn.classList.toggle('active', this.autoTrade);
            autoBtn.textContent = `🤖 Auto Trade: ${this.autoTrade ? 'ON' : 'OFF'}`;
        }
    }

    loadInitialData() {
        // Generate initial candle history
        this.candleData = generateSampleDataset();
        console.log('Loaded', this.candleData.length, 'candles for simulation');
    }

    start() {
        if (this.isRunning) return;
        
        this.isRunning = true;
        this.isPaused = false;
        
        document.getElementById('startBtn').disabled = true;
        document.getElementById('pauseBtn').disabled = false;
        
        this.runSimulation();
    }

    toggleAutoTrade() {
        this.autoTrade = !this.autoTrade;
        const btn = document.getElementById('autoTradeBtn');
        if (btn) {
            btn.classList.toggle('active', this.autoTrade);
            btn.textContent = `🤖 Auto Trade: ${this.autoTrade ? 'ON' : 'OFF'}`;
        }

        // If enabling auto trade, start simulation automatically
        if (this.autoTrade && !this.isRunning) {
            this.start();
        }
    }

    pause() {
        this.isPaused = !this.isPaused;
        
        const pauseBtn = document.getElementById('pauseBtn');
        pauseBtn.textContent = this.isPaused ? '▶ Resume' : '⏸ Pause';
        
        if (!this.isPaused) {
            this.runSimulation();
        }
    }

    reset() {
        // Stop simulation
        this.isRunning = false;
        this.isPaused = false;
        if (this.interval) {
            clearTimeout(this.interval);
            this.interval = null;
        }
        
        // Reset state
        this.marketDataGenerator.reset();
        this.tradingEngine.reset();
        this.visualizationManager.reset();
        
        // Reload data
        this.loadInitialData();
        this.currentCandleIndex = 0;
        
        // Reset UI
        document.getElementById('startBtn').disabled = false;
        document.getElementById('pauseBtn').disabled = true;
        document.getElementById('pauseBtn').textContent = '⏸ Pause';
        
        console.log('System reset complete');
    }

    toggleSpeed() {
        this.speedIndex = (this.speedIndex + 1) % this.speedOptions.length;
        this.speed = this.speedOptions[this.speedIndex];
        
        const speedBtn = document.getElementById('speedBtn');
        speedBtn.textContent = `⚡ Speed: ${this.speed}x`;
        
        console.log('Speed changed to', this.speed + 'x');
    }

    runSimulation() {
        if (!this.isRunning || this.isPaused) return;
        
        // Check if we have more data
        if (this.currentCandleIndex >= this.candleData.length) {
            // Generate more data on the fly
            const newCandle = this.marketDataGenerator.generateCandle();
            this.candleData.push(newCandle);
        }
        
        // Get current candle
        const candle = this.candleData[this.currentCandleIndex];
        
        // Process candle through trading engine
        const result = this.tradingEngine.processCandle(candle);
        
        // Add policy usage to metrics for display
        result.metrics.policyUsage = this.tradingEngine.policyUsage;
        
        // Update visualization
        this.visualizationManager.updateCharts(result);
        this.visualizationManager.updateStatsDisplay(result);
        
        // Move to next candle
        this.currentCandleIndex++;
        
        // Calculate delay based on speed (base delay: 1000ms = 1 second per candle)
        const baseDelay = 1000;
        const delay = baseDelay / this.speed;
        
        // Schedule next candle
        this.interval = setTimeout(() => this.runSimulation(), delay);
    }
}

// Initialize app when page loads
let app;

window.addEventListener('DOMContentLoaded', () => {
    console.log('Adaptive Execution Engine - Visualization Loaded');
    app = new TradingSimulationApp();
    console.log('Ready to start trading simulation');
});
