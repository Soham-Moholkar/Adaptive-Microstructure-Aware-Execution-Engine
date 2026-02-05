#ifndef EXEC_IEXECUTION_POLICY_HPP
#define EXEC_IEXECUTION_POLICY_HPP

#include "../core/Order.hpp"
#include "../core/Trade.hpp"
#include "../core/Candle.hpp"
#include <vector>
#include <string>

namespace exec {

// Forward declaration
class ExecutionEngine;

/**
 * @brief Abstract interface for execution policies.
 * 
 * An execution policy defines HOW to execute an order:
 * - AggressiveMarketPolicy: Execute immediately at current price
 * - TWAPSlicePolicy: Time-slice the order across multiple intervals
 * - AbortPolicy: Don't execute (market conditions too hostile)
 * 
 * This is the Strategy Pattern applied to order execution.
 * 
 * WHY THIS MATTERS:
 * By encapsulating execution logic in pluggable policies, we can:
 * 1. Dynamically choose the best execution method based on real-time conditions
 * 2. Test and compare different execution strategies
 * 3. Extend the system with new policies without modifying core logic
 * 
 * The ExecutionPolicyRouter selects which policy to use based on
 * microstructure stress metrics - this is the patentable innovation.
 */
class IExecutionPolicy {
public:
    virtual ~IExecutionPolicy() = default;

    /**
     * @brief Execute an order using this policy.
     * 
     * @param order The order to execute
     * @param currentCandle Current market candle
     * @param execEngine ExecutionEngine for fill simulation
     * @return std::vector<core::Trade> Resulting trades (may be empty if aborted)
     */
    [[nodiscard]] virtual std::vector<core::Trade> 
    execute(const core::Order& order, 
            const core::Candle& currentCandle,
            ExecutionEngine& execEngine) const = 0;

    /**
     * @brief Get the policy name for logging/reporting.
     * 
     * @return std::string Policy identifier
     */
    [[nodiscard]] virtual std::string name() const = 0;
};

} // namespace exec

#endif // EXEC_IEXECUTION_POLICY_HPP
