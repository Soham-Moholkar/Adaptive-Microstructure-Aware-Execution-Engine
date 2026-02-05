#include "include/core/Candle.hpp"

namespace core {

Candle::Candle(std::int64_t timestamp, double open, double high, double low, 
               double close, double volume) noexcept
    : _timestamp(timestamp), _open(open), _high(high), _low(low), 
      _close(close), _volume(volume) {}

std::ostream& operator<<(std::ostream& os, const Candle& c) {
    os << "Candle[ts=" << c._timestamp 
       << ", O=" << c._open 
       << ", H=" << c._high 
       << ", L=" << c._low 
       << ", C=" << c._close 
       << ", V=" << c._volume << "]";
    return os;
}

} // namespace core
