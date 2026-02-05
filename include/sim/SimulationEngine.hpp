#ifndef SIM_SIMULATION_ENGINE_HPP
#define SIM_SIMULATION_ENGINE_HPP

#include "../data/IMarketDataFeed.hpp"
#include "../strategy/IStrategy.hpp"
#include "../micro/IMicrostructureAnalyzer.hpp"
#include "../exec/ExecutionPolicyRouter.hpp"
#include "../exec/ExecutionEngine.hpp"
#include "../core/PortfolioManager.hpp"
#include "../core/RiskEngine.hpp"
#include "../report/ReportGenerator.hpp"
#include <memory>
#include <vector>

namespace sim {

/**
 * @brief Main simulation orchestrator for backtesting.
 * 
 * This is the "brain" that coordinates all components:
 * 1. Reads market data from feed
 * 2. Runs trading strategy to get intent (ENTER/EXIT/HOLD)
 * 3. Analyzes microstructure stress
 * 4. Routes to appropriate execution policy
 * 5. Simulates fills and updates portfolio
 * 6. Enforces risk limits
 * 7. Logs all decisions for audit
 * 
 * ARCHITECTURE NOTES:
 * 
 * This class uses dependency injection via constructor. All components
 * are passed in as unique_ptrs, giving this class ownership.
 * 
 * This design enables:
 * - Easy testing (mock components)
 * - Configuration flexibility
 * - Clear separation of concerns
 * 
 * The run() method implements the main event loop, which is the
 * canonical flow for any backtesting/simulation engine.
 */
class SimulationEngine {
public:
    /**
     * @brief Construct a new SimulationEngine with all dependencies.
     * 
     * @param feed Market data feed (takes ownership)
     * @param strategy Trading strategy (takes ownership)
     * @param analyzer Microstructure analyzer (takes ownership)
     * @param router Execution policy router (moved in)
     * @param portfolio Portfolio manager (moved in)
     * @param risk Risk engine (moved in)
     * @param maxRecentCandles Maximum candles to keep in rolling window
     */
    SimulationEngine(std::unique_ptr<data::IMarketDataFeed> feed,
                     std::unique_ptr<strategy::IStrategy> strategy,
                     std::unique_ptr<micro::IMicrostructureAnalyzer> analyzer,
                     exec::ExecutionPolicyRouter router,
                     core::PortfolioManager portfolio,
                     core::RiskEngine risk,
                     std::size_t maxRecentCandles = 50);

    /**
     * @brief Run the complete simulation.
     * 
     * This is the main entry point. It executes the full backtest loop:
     * - Process each candle from the feed
     * - Generate strategy signals
     * - Analyze microstructure
     * - Route and execute orders
     * - Update portfolio and check risk
     * - Log all decisions
     * 
     * After completion, exports report to CSV and prints summary.
     */
    void run();

    // Accessors for post-simulation analysis
    [[nodiscard]] const core::PortfolioManager& portfolio() const noexcept { 
        return _portfolio; 
    }
    [[nodiscard]] const report::ReportGenerator& report() const noexcept { 
        return _report; 
    }

private:
    // Core components
    std::unique_ptr<data::IMarketDataFeed> _feed;
    std::unique_ptr<strategy::IStrategy> _strategy;
    std::unique_ptr<micro::IMicrostructureAnalyzer> _analyzer;
    exec::ExecutionPolicyRouter _router;
    exec::ExecutionEngine _execEngine;
    core::PortfolioManager _portfolio;
    core::RiskEngine _risk;
    report::ReportGenerator _report;

    // State
    std::vector<core::Candle> _recentCandles;
    std::size_t _maxRecentCandles;

    // Helper methods
    void processCandle(const core::Candle& candle);
    void updateRecentCandles(const core::Candle& candle);
    core::Order buildOrder(DesiredAction action, double defaultQty) const;
};

} // namespace sim

#endif // SIM_SIMULATION_ENGINE_HPP
