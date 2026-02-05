#ifndef EXEC_EXECUTION_ENGINE_HPP
#define EXEC_EXECUTION_ENGINE_HPP

#include "../core/Order.hpp"
#include "../core/Trade.hpp"
#include "../core/Candle.hpp"
#include <vector>

namespace exec {

/**
 * @brief Low-level execution simulator for filling orders.
 * 
 * This class simulates how orders get filled in the market.
 * In a real system, this would interface with a broker API.
 * For backtesting, we simulate fills based on candle data.
 * 
 * IMPORTANT: This is the "physics engine" for trade execution.
 * It assumes simplified fill mechanics for backtesting:
 * - Market orders fill at candle close price
 * - Full fill is assumed (no partial fills)
 * - No realistic slippage model (future enhancement)
 * 
 * The ExecutionPolicies use this engine to simulate fills.
 */
class ExecutionEngine {
public:
    ExecutionEngine() = default;

    /**
     * @brief Simulate an immediate market order fill.
     * 
     * Assumes the entire order fills at the current candle's close price.
     * 
     * @param order Order to fill
     * @param candle Current market candle
     * @return core::Trade The resulting fill
     */
    [[nodiscard]] core::Trade 
    fillMarket(const core::Order& order, const core::Candle& candle) const;

    /**
     * @brief Simulate a time-sliced (TWAP-style) order fill.
     * 
     * Splits the order into N equal slices and simulates filling each slice.
     * In this backtesting version, we use the same candle for all slices
     * (since we don't have future candles yet). In a real system, this would
     * spread fills across multiple time intervals.
     * 
     * @param order Order to fill
     * @param candle Current market candle (used for all slices in this simple version)
     * @param numSlices Number of slices to split the order into
     * @return std::vector<core::Trade> Vector of fill trades
     */
    [[nodiscard]] std::vector<core::Trade> 
    fillSlices(const core::Order& order, const core::Candle& candle, 
               std::size_t numSlices) const;
};

} // namespace exec

#endif // EXEC_EXECUTION_ENGINE_HPP
