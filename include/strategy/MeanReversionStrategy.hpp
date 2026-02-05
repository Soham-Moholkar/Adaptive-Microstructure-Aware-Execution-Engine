#ifndef STRATEGY_MEAN_REVERSION_STRATEGY_HPP
#define STRATEGY_MEAN_REVERSION_STRATEGY_HPP

#include "IStrategy.hpp"
#include <deque>

namespace strategy {

/**
 * @brief Simple mean reversion strategy using moving average.
 * 
 * Logic:
 * - Maintains a rolling window of recent closing prices
 * - Calculates moving average (MA)
 * - If price < MA * (1 - entry threshold), signal ENTER_LONG
 * - If price > MA * (1 + exit threshold), signal EXIT_LONG
 * - Otherwise HOLD
 * 
 * This is a baseline strategy for demonstration purposes.
 * The key insight: this strategy only produces INTENT. The actual
 * execution (market vs TWAP vs abort) is determined by the
 * ExecutionPolicyRouter based on microstructure conditions.
 */
class MeanReversionStrategy : public IStrategy {
public:
    /**
     * @brief Construct a new MeanReversionStrategy
     * 
     * @param windowSize Number of candles for moving average calculation
     * @param entryThreshold Fraction below MA to trigger entry (e.g., 0.02 = 2%)
     * @param exitThreshold Fraction above MA to trigger exit (e.g., 0.02 = 2%)
     */
    MeanReversionStrategy(std::size_t windowSize = 20,
                          double entryThreshold = 0.02,
                          double exitThreshold = 0.02) noexcept;

    [[nodiscard]] sim::DesiredAction onCandle(const core::Candle& candle) override;
    [[nodiscard]] std::string name() const override { return "MeanReversion"; }

private:
    std::deque<double> _priceWindow;
    std::size_t _windowSize;
    double _entryThreshold;
    double _exitThreshold;
    bool _inPosition;  // Track if we've signaled entry (simple state for demo)

    [[nodiscard]] double calculateAverage() const noexcept;
};

} // namespace strategy

#endif // STRATEGY_MEAN_REVERSION_STRATEGY_HPP
