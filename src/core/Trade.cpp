#include "include/core/Trade.hpp"

namespace core {

std::ostream& operator<<(std::ostream& os, const Trade& t) {
    os << "Trade[" << (t.side == Side::BUY ? "BUY" : "SELL")
       << ", qty=" << t.qtyFilled
       << ", price=" << t.avgFillPrice
       << ", ts=" << t.timestamp << "]";
    return os;
}

} // namespace core
