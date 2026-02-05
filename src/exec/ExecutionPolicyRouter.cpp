#include "include/exec/ExecutionPolicyRouter.hpp"

namespace exec {

ExecutionPolicyRouter::ExecutionPolicyRouter()
    : _aggressivePolicy(std::make_unique<AggressiveMarketPolicy>()),
      _twapPolicy(std::make_unique<TWAPSlicePolicy>(4)),
      _abortPolicy(std::make_unique<AbortPolicy>()) {}

const IExecutionPolicy& ExecutionPolicyRouter::choosePolicy(
    const micro::MicrostructureSnapshot& snapshot,
    const core::Order& order) const noexcept {
    
    (void)order; // Order details could be used for more sophisticated routing
    
    // ROUTING DECISION LOGIC
    // This is the patentable core: adaptive policy selection based on
    // real-time microstructure stress assessment
    
    // RULE 1: Abort if extreme stress detected
    if (snapshot.volatilityBurstScore > ABORT_VOLATILITY_THRESHOLD ||
        snapshot.slippageRiskScore > ABORT_SLIPPAGE_THRESHOLD) {
        // Market is too hostile - don't execute
        return *_abortPolicy;
    }
    
    // RULE 2: Use TWAP if moderate slippage risk
    if (snapshot.slippageRiskScore > TWAP_SLIPPAGE_THRESHOLD) {
        // Order size is significant relative to liquidity - slice it
        return *_twapPolicy;
    }
    
    // RULE 3: Use aggressive market execution if conditions are favorable
    // Low volatility, good liquidity, low slippage risk
    return *_aggressivePolicy;
}

} // namespace exec
