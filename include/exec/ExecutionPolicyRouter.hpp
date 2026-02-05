#ifndef EXEC_EXECUTION_POLICY_ROUTER_HPP
#define EXEC_EXECUTION_POLICY_ROUTER_HPP

/*******************************************************************************
 * INTELLECTUAL PROPERTY NOTICE
 *******************************************************************************
 * 
 * This ExecutionPolicyRouter embodies the core patentable innovation of this
 * trading system: ADAPTIVE MICROSTRUCTURE-AWARE EXECUTION ROUTING.
 * 
 * NOVEL CONTRIBUTION:
 * 
 * Traditional algorithmic trading systems focus on WHEN to trade (price signals,
 * technical indicators, etc.). They typically execute trades using a fixed
 * execution method (e.g., always market orders, always TWAP).
 * 
 * This system introduces a second layer of intelligence: HOW to execute based
 * on real-time microstructure stress assessment.
 * 
 * The router dynamically selects an execution policy (AggressiveMarket, TWAPSlice,
 * or Abort) by analyzing:
 * 1. Volatility burst score - is the market whipsawing RIGHT NOW?
 * 2. Liquidity score - how much volume is available RIGHT NOW?
 * 3. Slippage risk score - how large is our order relative to available liquidity?
 * 
 * This is NOT traditional market making or HFT. This is RETAIL-FOCUSED execution
 * quality management. The goal is to protect retail traders from adverse execution
 * conditions that would erode alpha from their strategy signals.
 * 
 * KEY DIFFERENTIATORS FOR PATENT:
 * 
 * 1. Real-time microstructure stress quantification for retail order sizing
 * 2. Dynamic policy routing based on execution pain metrics (not price signals)
 * 3. Explicit abort capability when conditions are too hostile
 * 4. Separation of "what to trade" (strategy) from "how to trade" (execution)
 * 5. Auditable, explainable decision logic (regulatory compliance friendly)
 * 
 * BUSINESS VALUE:
 * 
 * - Improves execution quality for retail algorithmic traders
 * - Reduces slippage and market impact costs
 * - Provides defensive risk management at the execution layer
 * - Generates audit trails for regulatory scrutiny
 * - Can be licensed to retail trading platforms, robo-advisors, etc.
 * 
 * This code represents research-grade implementation suitable for patent filing.
 * The decision thresholds are tunable parameters that can be optimized via
 * machine learning in production systems.
 * 
 ******************************************************************************/

#include "IExecutionPolicy.hpp"
#include "AggressiveMarketPolicy.hpp"
#include "TWAPSlicePolicy.hpp"
#include "AbortPolicy.hpp"
#include "../micro/IMicrostructureAnalyzer.hpp"
#include <memory>

namespace exec {

/**
 * @brief Adaptive execution policy router based on microstructure stress.
 * 
 * This is the intelligent decision engine that selects the optimal execution
 * policy based on current market microstructure conditions.
 * 
 * ROUTING LOGIC (tunable thresholds):
 * 
 * 1. If extreme stress detected => ABORT
 *    - Volatility burst > 0.8 (market is whipsawing)
 *    - OR slippage risk > 0.7 (order too large for liquidity)
 * 
 * 2. Else if moderate stress => TWAP SLICE
 *    - Slippage risk > 0.4 (order size needs to be split)
 * 
 * 3. Else (low stress) => AGGRESSIVE MARKET
 *    - Conditions are favorable for immediate execution
 * 
 * The router owns instances of each policy and returns references.
 * It uses RAII and smart pointers for clean memory management.
 */
class ExecutionPolicyRouter {
public:
    /**
     * @brief Construct a new ExecutionPolicyRouter with default policies.
     */
    ExecutionPolicyRouter();

    /**
     * @brief Choose the optimal execution policy based on microstructure snapshot.
     * 
     * This is the core decision function. It applies the routing logic
     * to select which policy to use for the given order.
     * 
     * @param snapshot Current microstructure stress metrics
     * @param order The order we're considering executing
     * @return const IExecutionPolicy& Reference to the chosen policy
     * 
     * [[nodiscard]] - Ignoring this return value is almost certainly a bug
     */
    [[nodiscard]] const IExecutionPolicy& 
    choosePolicy(const micro::MicrostructureSnapshot& snapshot,
                 const core::Order& order) const noexcept;

    // Tunable threshold accessors (for optimization/backtesting)
    [[nodiscard]] double abortVolatilityThreshold() const noexcept { 
        return ABORT_VOLATILITY_THRESHOLD; 
    }
    [[nodiscard]] double abortSlippageThreshold() const noexcept { 
        return ABORT_SLIPPAGE_THRESHOLD; 
    }
    [[nodiscard]] double twapSlippageThreshold() const noexcept { 
        return TWAP_SLIPPAGE_THRESHOLD; 
    }

private:
    // Policy instances (owned by this router)
    std::unique_ptr<AggressiveMarketPolicy> _aggressivePolicy;
    std::unique_ptr<TWAPSlicePolicy> _twapPolicy;
    std::unique_ptr<AbortPolicy> _abortPolicy;

    // Tunable decision thresholds
    static constexpr double ABORT_VOLATILITY_THRESHOLD = 0.8;
    static constexpr double ABORT_SLIPPAGE_THRESHOLD = 0.7;
    static constexpr double TWAP_SLIPPAGE_THRESHOLD = 0.4;
};

} // namespace exec

#endif // EXEC_EXECUTION_POLICY_ROUTER_HPP
