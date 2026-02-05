#ifndef EXEC_AGGRESSIVE_MARKET_POLICY_HPP
#define EXEC_AGGRESSIVE_MARKET_POLICY_HPP

#include "IExecutionPolicy.hpp"
#include "ExecutionEngine.hpp"

namespace exec {

/**
 * @brief Aggressive market execution policy.
 * 
 * This policy executes the entire order immediately at the current
 * market price (candle close). It's the fastest execution method
 * but also the highest market impact / slippage risk.
 * 
 * WHEN TO USE:
 * - Microstructure conditions are favorable (low volatility, high liquidity)
 * - Order size is small relative to available volume
 * - Speed of execution is more important than minimizing impact
 * 
 * The ExecutionPolicyRouter selects this policy when conditions
 * indicate low execution stress.
 */
class AggressiveMarketPolicy : public IExecutionPolicy {
public:
    AggressiveMarketPolicy() = default;

    [[nodiscard]] std::vector<core::Trade> 
    execute(const core::Order& order, 
            const core::Candle& currentCandle,
            ExecutionEngine& execEngine) const override;

    [[nodiscard]] std::string name() const override { return "AggressiveMarket"; }
};

} // namespace exec

#endif // EXEC_AGGRESSIVE_MARKET_POLICY_HPP
