#ifndef EXEC_ABORT_POLICY_HPP
#define EXEC_ABORT_POLICY_HPP

#include "IExecutionPolicy.hpp"

namespace exec {

/**
 * @brief Abort execution policy - do not execute.
 * 
 * This policy returns an empty trade vector, meaning no execution occurs.
 * It's used when market conditions are too hostile to trade safely.
 * 
 * WHEN TO USE:
 * - Extreme volatility burst (market is whipsawing)
 * - Very high slippage risk (order size >> available liquidity)
 * - Protecting against adverse execution conditions
 * 
 * The ExecutionPolicyRouter selects this policy when conditions
 * indicate severe execution stress (e.g., volatilityBurstScore > 0.8
 * or slippageRiskScore > 0.7).
 * 
 * WHY THIS MATTERS:
 * In retail trading, sometimes the best trade is NO trade. This policy
 * implements "execution quality risk management" - a key differentiator
 * from naive algo trading systems that always execute strategy signals.
 * 
 * This defensive capability is part of the patentable innovation:
 * dynamically choosing to abort based on microstructure stress.
 */
class AbortPolicy : public IExecutionPolicy {
public:
    AbortPolicy() = default;

    [[nodiscard]] std::vector<core::Trade> 
    execute(const core::Order& order, 
            const core::Candle& currentCandle,
            ExecutionEngine& execEngine) const override;

    [[nodiscard]] std::string name() const override { return "Abort"; }
};

} // namespace exec

#endif // EXEC_ABORT_POLICY_HPP
