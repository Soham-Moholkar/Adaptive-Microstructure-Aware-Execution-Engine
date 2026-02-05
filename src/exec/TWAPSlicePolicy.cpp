#include "include/exec/TWAPSlicePolicy.hpp"

namespace exec {

TWAPSlicePolicy::TWAPSlicePolicy(std::size_t numSlices) noexcept
    : _numSlices(numSlices) {}

std::vector<core::Trade> TWAPSlicePolicy::execute(
    const core::Order& order, 
    const core::Candle& currentCandle,
    ExecutionEngine& execEngine) const {
    
    // Execute order as multiple time-sliced trades
    return execEngine.fillSlices(order, currentCandle, _numSlices);
}

} // namespace exec
