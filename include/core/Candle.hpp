#ifndef CORE_CANDLE_HPP
#define CORE_CANDLE_HPP

#include <cstdint>
#include <ostream>

namespace core {

/**
 * @brief Immutable representation of an OHLCV market candle.
 * 
 * Represents a time slice of market data (e.g., 1-minute bar).
 * All members are const to enforce immutability after construction.
 * This is the fundamental market data atom for the simulation.
 */
class Candle {
public:
    /**
     * @brief Construct a new Candle object
     * 
     * @param timestamp Unix epoch seconds
     * @param open Opening price
     * @param high Highest price during period
     * @param low Lowest price during period
     * @param close Closing price
     * @param volume Total volume traded during period
     */
    Candle(std::int64_t timestamp, double open, double high, double low, 
           double close, double volume) noexcept;

    // Accessors
    [[nodiscard]] std::int64_t timestamp() const noexcept { return _timestamp; }
    [[nodiscard]] double open() const noexcept { return _open; }
    [[nodiscard]] double high() const noexcept { return _high; }
    [[nodiscard]] double low() const noexcept { return _low; }
    [[nodiscard]] double close() const noexcept { return _close; }
    [[nodiscard]] double volume() const noexcept { return _volume; }

    // Derived metrics
    [[nodiscard]] double range() const noexcept { return _high - _low; }
    [[nodiscard]] double midpoint() const noexcept { return (_high + _low) / 2.0; }

    // Debug output
    friend std::ostream& operator<<(std::ostream& os, const Candle& c);

private:
    std::int64_t _timestamp;
    double _open;
    double _high;
    double _low;
    double _close;
    double _volume;
};

} // namespace core

#endif // CORE_CANDLE_HPP
