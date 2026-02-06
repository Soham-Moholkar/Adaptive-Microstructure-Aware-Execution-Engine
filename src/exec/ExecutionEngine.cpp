#include "include/exec/ExecutionEngine.hpp"

namespace exec {

core::Trade ExecutionEngine::fillMarket(const core::Order& order, 
                                       const core::Candle& candle) const {
    // Simulate immediate market order fill at candle close price
    return core::Trade(
        order.side,
        order.qty,
        candle.close(),
        candle.timestamp()
    );
}

std::vector<core::Trade> ExecutionEngine::fillSlices(
    const core::Order& order, 
    const core::Candle& candle, 
    std::size_t numSlices) const {
    
    std::vector<core::Trade> trades;
    
    if (numSlices == 0) {
        return trades; // Empty result
    }

    trades.reserve(numSlices);
    
    // Split order into equal slices
    double qtyPerSlice = order.qty / static_cast<double>(numSlices);
    
    for (std::size_t i = 0; i < numSlices; ++i) {
        // In a real system, each slice would be filled at a different time/price
        // For this backtesting version, we use the same candle close price
        trades.emplace_back(
            order.side,
            qtyPerSlice,
            candle.close(),
            candle.timestamp()
        );
    }
    
    return trades;
}

} // namespace exec
