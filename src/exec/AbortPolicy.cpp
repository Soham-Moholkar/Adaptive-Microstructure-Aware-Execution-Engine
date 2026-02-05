#include "include/exec/AbortPolicy.hpp"

namespace exec {

std::vector<core::Trade> AbortPolicy::execute(
    const core::Order& order, 
    const core::Candle& currentCandle,
    ExecutionEngine& execEngine) const {
    
    // Suppress unused parameter warnings
    (void)order;
    (void)currentCandle;
    (void)execEngine;
    
    // Don't execute - return empty vector
    // This signals that the order was aborted due to hostile market conditions
    return std::vector<core::Trade>{};
}

} // namespace exec
