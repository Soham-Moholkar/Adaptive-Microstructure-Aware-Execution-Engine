#ifndef EXEC_TWAP_SLICE_POLICY_HPP
#define EXEC_TWAP_SLICE_POLICY_HPP

#include "IExecutionPolicy.hpp"
#include "ExecutionEngine.hpp"

namespace exec {

/**
 * @brief Time-Weighted Average Price (TWAP) slice execution policy.
 * 
 * This policy breaks the order into multiple smaller slices to reduce
 * market impact and execution risk. It's a common institutional execution
 * algorithm.
 * 
 * WHEN TO USE:
 * - Order size is moderate to large relative to liquidity
 * - Market is somewhat volatile but not extremely hostile
 * - Want to reduce market impact vs aggressive execution
 * 
 * The ExecutionPolicyRouter selects this policy when conditions
 * indicate moderate execution stress (e.g., slippageRiskScore > 0.4).
 * 
 * NOTE: In this backtesting version, we simulate slices within the
 * current candle. A production system would spread slices across
 * multiple future time intervals.
 */
class TWAPSlicePolicy : public IExecutionPolicy {
public:
    /**
     * @brief Construct a new TWAPSlicePolicy
     * 
     * @param numSlices Number of slices to split orders into (default 4)
     */
    explicit TWAPSlicePolicy(std::size_t numSlices = 4) noexcept;

    [[nodiscard]] std::vector<core::Trade> 
    execute(const core::Order& order, 
            const core::Candle& currentCandle,
            ExecutionEngine& execEngine) const override;

    [[nodiscard]] std::string name() const override { return "TWAPSlice"; }

private:
    std::size_t _numSlices;
};

} // namespace exec

#endif // EXEC_TWAP_SLICE_POLICY_HPP
