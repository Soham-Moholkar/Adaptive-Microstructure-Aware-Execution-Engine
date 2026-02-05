/*******************************************************************************
 * ADAPTIVE MICROSTRUCTURE-AWARE EXECUTION ENGINE
 * Main Entry Point
 *******************************************************************************
 * 
 * This is a research-grade backtesting engine for retail algorithmic trading
 * that demonstrates adaptive execution policy routing based on real-time
 * microstructure stress assessment.
 * 
 * KEY INNOVATION:
 * Unlike traditional algo trading systems that focus only on WHEN to trade,
 * this system adds intelligence about HOW to execute trades by analyzing:
 * - Volatility burst (is the market whipsawing right now?)
 * - Liquidity quality (how much volume is available?)
 * - Slippage risk (how large is our order relative to liquidity?)
 * 
 * Based on these metrics, the ExecutionPolicyRouter dynamically selects:
 * - AggressiveMarket: Fast execution when conditions are favorable
 * - TWAPSlice: Careful time-slicing when order size is significant
 * - Abort: Don't trade when conditions are too hostile
 * 
 * This separation of strategy intent from execution quality management is
 * the patentable core of the system.
 * 
 ******************************************************************************/

#include "include/sim/SimulationEngine.hpp"
#include "include/data/CSVMarketDataFeed.hpp"
#include "include/strategy/MeanReversionStrategy.hpp"
#include "include/micro/BasicMicrostructureAnalyzer.hpp"
#include "include/exec/ExecutionPolicyRouter.hpp"
#include "include/core/PortfolioManager.hpp"
#include "include/core/RiskEngine.hpp"

#include <iostream>
#include <memory>
#include <exception>

int main() {
    try {
        std::cout << "\n";
        std::cout << "===============================================\n";
        std::cout << " ADAPTIVE EXECUTION ENGINE - RESEARCH BACKTEST\n";
        std::cout << "===============================================\n\n";

        // Configuration parameters
        const std::string dataFilePath = "data/sample_feed.csv";
        const double startingCash = 100000.0;  // Initial capital
        const double maxPositionQty = 100.0;   // Max position size (units)
        const double maxDrawdownPct = 0.15;    // Max 15% drawdown from peak

        // Component 1: Market Data Feed
        std::cout << "Loading market data from: " << dataFilePath << "\n";
        auto feed = std::make_unique<data::CSVMarketDataFeed>(dataFilePath);

        // Component 2: Trading Strategy
        std::cout << "Initializing mean reversion strategy...\n";
        auto strategy = std::make_unique<strategy::MeanReversionStrategy>(
            20,    // Window size for moving average
            0.02,  // Entry threshold (2% below MA)
            0.02   // Exit threshold (2% above MA)
        );

        // Component 3: Microstructure Analyzer
        std::cout << "Initializing microstructure analyzer...\n";
        auto analyzer = std::make_unique<micro::BasicMicrostructureAnalyzer>(5);

        // Component 4: Execution Policy Router (THE PATENTABLE CORE)
        std::cout << "Initializing adaptive execution policy router...\n";
        exec::ExecutionPolicyRouter router;

        // Component 5: Portfolio Manager
        std::cout << "Initializing portfolio with cash: " << startingCash << "\n";
        core::PortfolioManager portfolio(startingCash);

        // Component 6: Risk Engine
        std::cout << "Initializing risk engine...\n";
        core::RiskEngine risk(maxPositionQty, maxDrawdownPct, startingCash);

        // Component 7: Simulation Engine (orchestrates everything)
        std::cout << "Building simulation engine...\n\n";
        sim::SimulationEngine simulation(
            std::move(feed),
            std::move(strategy),
            std::move(analyzer),
            std::move(router),
            std::move(portfolio),
            std::move(risk),
            50  // Keep last 50 candles in memory
        );

        // Run the backtest
        simulation.run();

        // Display final results
        const auto& finalPortfolio = simulation.portfolio();
        double finalCash = finalPortfolio.cash();
        double finalPosition = finalPortfolio.positionQty();
        double realizedPnL = finalPortfolio.realizedPnL();

        std::cout << "\nFINAL PORTFOLIO STATE:\n";
        std::cout << "  Cash:          " << finalCash << "\n";
        std::cout << "  Position:      " << finalPosition << " units\n";
        std::cout << "  Realized PnL:  " << realizedPnL << "\n";

        std::cout << "\nBacktest completed successfully.\n";
        std::cout << "See run_report.csv for detailed audit trail.\n\n";

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "\nERROR: " << e.what() << "\n\n";
        return 1;
    } catch (...) {
        std::cerr << "\nUNKNOWN ERROR occurred.\n\n";
        return 1;
    }
}
