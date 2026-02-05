#ifndef STRATEGY_ISTRATEGY_HPP
#define STRATEGY_ISTRATEGY_HPP

#include "../core/Candle.hpp"
#include "../sim/Types.hpp"
#include <string>

namespace strategy {

/**
 * @brief Abstract interface for trading strategies.
 * 
 * A strategy analyzes market data and produces a DesiredAction (intent).
 * It does NOT directly execute trades or manage positions - that's the
 * job of the execution layer.
 * 
 * This separation of concerns allows:
 * - Strategy focuses purely on WHAT to do (alpha generation)
 * - Execution layer focuses on HOW to do it (execution quality)
 * 
 * This is standard industry practice in institutional trading systems.
 */
class IStrategy {
public:
    virtual ~IStrategy() = default;

    /**
     * @brief Process a new candle and generate trading intent.
     * 
     * @param candle The latest market candle
     * @return sim::DesiredAction The desired action (ENTER_LONG, EXIT_LONG, HOLD)
     */
    [[nodiscard]] virtual sim::DesiredAction onCandle(const core::Candle& candle) = 0;

    /**
     * @brief Get the strategy name for logging/reporting.
     * 
     * @return std::string Strategy identifier
     */
    [[nodiscard]] virtual std::string name() const = 0;
};

} // namespace strategy

#endif // STRATEGY_ISTRATEGY_HPP
