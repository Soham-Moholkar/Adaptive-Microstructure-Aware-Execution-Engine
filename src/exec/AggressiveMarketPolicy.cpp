#include "include/exec/AggressiveMarketPolicy.hpp"

namespace exec {

std::vector<core::Trade> AggressiveMarketPolicy::execute(
    const core::Order& order, 
    const core::Candle& currentCandle,
    ExecutionEngine& execEngine) const {
    
    // Execute entire order immediately at market
    core::Trade trade = execEngine.fillMarket(order, currentCandle);
    
    // Return single trade in vector
    return std::vector<core::Trade>{trade};
}

} // namespace exec
