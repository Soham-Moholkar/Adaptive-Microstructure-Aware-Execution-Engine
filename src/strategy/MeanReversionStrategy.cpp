#include "include/strategy/MeanReversionStrategy.hpp"
#include <numeric>

namespace strategy {

MeanReversionStrategy::MeanReversionStrategy(std::size_t windowSize,
                                            double entryThreshold,
                                            double exitThreshold) noexcept
    : _windowSize(windowSize),
      _entryThreshold(entryThreshold),
      _exitThreshold(exitThreshold),
      _inPosition(false) {}

sim::DesiredAction MeanReversionStrategy::onCandle(const core::Candle& candle) {
    // Add current close to window
    _priceWindow.push_back(candle.close());
    
    // Maintain window size
    if (_priceWindow.size() > _windowSize) {
        _priceWindow.pop_front();
    }
    
    // Need full window before trading
    if (_priceWindow.size() < _windowSize) {
        return sim::DesiredAction::HOLD;
    }
    
    // Calculate moving average
    double ma = calculateAverage();
    double currentPrice = candle.close();
    
    // Mean reversion logic
    if (!_inPosition && currentPrice < ma * (1.0 - _entryThreshold)) {
        // Price is significantly below MA - enter long
        _inPosition = true;
        return sim::DesiredAction::ENTER_LONG;
    } else if (_inPosition && currentPrice > ma * (1.0 + _exitThreshold)) {
        // Price is significantly above MA - exit long
        _inPosition = false;
        return sim::DesiredAction::EXIT_LONG;
    }
    
    return sim::DesiredAction::HOLD;
}

double MeanReversionStrategy::calculateAverage() const noexcept {
    if (_priceWindow.empty()) {
        return 0.0;
    }
    
    double sum = std::accumulate(_priceWindow.begin(), _priceWindow.end(), 0.0);
    return sum / static_cast<double>(_priceWindow.size());
}

} // namespace strategy
