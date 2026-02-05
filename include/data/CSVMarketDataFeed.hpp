#ifndef DATA_CSV_MARKET_DATA_FEED_HPP
#define DATA_CSV_MARKET_DATA_FEED_HPP

#include "IMarketDataFeed.hpp"
#include <string>
#include <fstream>
#include <vector>

namespace data {

/**
 * @brief CSV-based market data feed for backtesting.
 * 
 * Reads historical candle data from a CSV file with the format:
 *   timestamp,open,high,low,close,volume
 * 
 * The first row is assumed to be a header and is skipped.
 * Each subsequent row is parsed into a Candle object.
 * 
 * This implementation loads all data into memory at construction time
 * for simplicity. Production systems might use streaming I/O.
 */
class CSVMarketDataFeed : public IMarketDataFeed {
public:
    /**
     * @brief Construct a new CSVMarketDataFeed
     * 
     * @param filePath Path to the CSV file
     * @throws std::runtime_error if file cannot be opened or parsed
     */
    explicit CSVMarketDataFeed(const std::string& filePath);

    [[nodiscard]] bool hasNext() const override;
    [[nodiscard]] core::Candle next() override;

private:
    std::vector<core::Candle> _candles;
    std::size_t _currentIndex;

    void loadFromFile(const std::string& filePath);
};

} // namespace data

#endif // DATA_CSV_MARKET_DATA_FEED_HPP
