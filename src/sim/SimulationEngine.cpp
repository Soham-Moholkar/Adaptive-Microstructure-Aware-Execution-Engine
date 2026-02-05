#include "include/sim/SimulationEngine.hpp"
#include <iostream>

namespace sim {

SimulationEngine::SimulationEngine(
    std::unique_ptr<data::IMarketDataFeed> feed,
    std::unique_ptr<strategy::IStrategy> strategy,
    std::unique_ptr<micro::IMicrostructureAnalyzer> analyzer,
    exec::ExecutionPolicyRouter router,
    core::PortfolioManager portfolio,
    core::RiskEngine risk,
    std::size_t maxRecentCandles)
    : _feed(std::move(feed)),
      _strategy(std::move(strategy)),
      _analyzer(std::move(analyzer)),
      _router(std::move(router)),
      _execEngine(),
      _portfolio(std::move(portfolio)),
      _risk(std::move(risk)),
      _report(),
      _maxRecentCandles(maxRecentCandles) {}

void SimulationEngine::run() {
    std::cout << "Starting simulation...\n";
    std::cout << "Strategy: " << _strategy->name() << "\n";
    std::cout << "Initial equity: " << _portfolio.cash() << "\n\n";

    std::size_t stepCount = 0;
    
    while (_feed->hasNext()) {
        core::Candle candle = _feed->next();
        processCandle(candle);
        ++stepCount;
    }

    std::cout << "\nSimulation completed. Processed " << stepCount << " candles.\n";
    
    // Export report
    const std::string reportPath = "run_report.csv";
    if (_report.exportCSV(reportPath)) {
        std::cout << "Report exported to: " << reportPath << "\n";
    } else {
        std::cout << "Failed to export report.\n";
    }
    
    // Print summary
    _report.printSummary();
}

void SimulationEngine::processCandle(const core::Candle& candle) {
    // Update rolling window of recent candles
    updateRecentCandles(candle);
    
    // Get strategy signal
    DesiredAction action = _strategy->onCandle(candle);
    
    // Default: no policy chosen
    std::string chosenPolicyName = "N/A";
    
    // If strategy wants to trade, analyze microstructure and execute
    if (action == DesiredAction::ENTER_LONG || action == DesiredAction::EXIT_LONG) {
        // Build order
        core::Order order = buildOrder(action, 10.0);  // Default qty = 10 units
        
        // Analyze microstructure
        micro::MicrostructureSnapshot snapshot = 
            _analyzer->analyze(_recentCandles, order.qty);
        
        // Choose execution policy
        const exec::IExecutionPolicy& policy = _router.choosePolicy(snapshot, order);
        chosenPolicyName = policy.name();
        
        // Execute order using chosen policy
        std::vector<core::Trade> trades = policy.execute(order, candle, _execEngine);
        
        // Apply trades to portfolio
        _portfolio.applyTrades(trades);
        
        // Check risk constraints
        double markPrice = candle.close();
        if (_risk.violatesExposure(_portfolio, markPrice)) {
            std::cout << "WARNING: Position exposure limit exceeded at timestamp " 
                      << candle.timestamp() << "\n";
        }
        if (_risk.violatesDrawdown(_portfolio, markPrice)) {
            std::cout << "WARNING: Drawdown limit exceeded at timestamp " 
                      << candle.timestamp() << "\n";
        }
        
        // Update peak equity
        _risk.updatePeakEquity(_portfolio.totalEquity(markPrice));
        
        // Log microstructure snapshot for this trade decision
        _report.logStep(candle.timestamp(), candle, snapshot, 
                       chosenPolicyName, _portfolio.totalEquity(markPrice));
    }
}

void SimulationEngine::updateRecentCandles(const core::Candle& candle) {
    _recentCandles.push_back(candle);
    
    // Maintain max window size
    if (_recentCandles.size() > _maxRecentCandles) {
        _recentCandles.erase(_recentCandles.begin());
    }
}

core::Order SimulationEngine::buildOrder(DesiredAction action, double defaultQty) const {
    if (action == DesiredAction::ENTER_LONG) {
        return core::Order(core::Side::BUY, defaultQty);
    } else if (action == DesiredAction::EXIT_LONG) {
        // Exit entire position
        double posQty = _portfolio.positionQty();
        if (posQty > 0.0) {
            return core::Order(core::Side::SELL, posQty);
        } else {
            // No position to exit - create dummy order with 0 qty
            return core::Order(core::Side::SELL, 0.0);
        }
    } else {
        // HOLD - shouldn't reach here, but return dummy order
        return core::Order(core::Side::BUY, 0.0);
    }
}

} // namespace sim
