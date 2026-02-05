#include "include/data/CSVMarketDataFeed.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace data {

CSVMarketDataFeed::CSVMarketDataFeed(const std::string& filePath)
    : _currentIndex(0) {
    loadFromFile(filePath);
}

bool CSVMarketDataFeed::hasNext() const {
    return _currentIndex < _candles.size();
}

core::Candle CSVMarketDataFeed::next() {
    if (!hasNext()) {
        throw std::runtime_error("No more candles available in feed");
    }
    return _candles[_currentIndex++];
}

void CSVMarketDataFeed::loadFromFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open CSV file: " + filePath);
    }

    std::string line;
    bool isHeader = true;

    while (std::getline(file, line)) {
        // Skip header row
        if (isHeader) {
            isHeader = false;
            continue;
        }

        // Skip empty lines
        if (line.empty()) {
            continue;
        }

        // Parse CSV row: timestamp,open,high,low,close,volume
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;

        while (std::getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() != 6) {
            throw std::runtime_error("Invalid CSV row format: " + line);
        }

        try {
            std::int64_t timestamp = std::stoll(tokens[0]);
            double open = std::stod(tokens[1]);
            double high = std::stod(tokens[2]);
            double low = std::stod(tokens[3]);
            double close = std::stod(tokens[4]);
            double volume = std::stod(tokens[5]);

            _candles.emplace_back(timestamp, open, high, low, close, volume);
        } catch (const std::exception& e) {
            throw std::runtime_error("Failed to parse CSV row: " + line + 
                                   " - " + e.what());
        }
    }

    if (_candles.empty()) {
        throw std::runtime_error("No valid candle data found in CSV file");
    }
}

} // namespace data
