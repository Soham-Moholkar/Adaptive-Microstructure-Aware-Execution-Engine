#ifndef DATA_IMARKET_DATA_FEED_HPP
#define DATA_IMARKET_DATA_FEED_HPP

#include "../core/Candle.hpp"

namespace data {

/**
 * @brief Abstract interface for market data feeds.
 * 
 * This interface defines the contract for any market data source
 * (CSV file, database, live stream, etc.). The simulation engine
 * depends only on this interface, not on concrete implementations.
 * 
 * This enables easy testing and swapping of data sources.
 */
class IMarketDataFeed {
public:
    virtual ~IMarketDataFeed() = default;

    /**
     * @brief Check if more data is available.
     * 
     * @return true if next() can be called
     */
    [[nodiscard]] virtual bool hasNext() const = 0;

    /**
     * @brief Retrieve the next candle from the feed.
     * 
     * @return core::Candle The next candle
     * @throws std::runtime_error if no more data available
     */
    [[nodiscard]] virtual core::Candle next() = 0;
};

} // namespace data

#endif // DATA_IMARKET_DATA_FEED_HPP
