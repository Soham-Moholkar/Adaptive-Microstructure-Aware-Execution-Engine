#ifndef CORE_TRADE_HPP
#define CORE_TRADE_HPP

#include "Order.hpp"
#include <cstdint>
#include <ostream>

namespace core {

/**
 * @brief Represents an executed trade (fill result).
 * 
 * After an order is executed (via a policy), we get one or more Trade objects
 * that describe the actual fill(s): side, quantity filled, and average fill price.
 */
struct Trade {
    Side side;
    double qtyFilled;
    double avgFillPrice;
    std::int64_t timestamp;

    Trade(Side s, double qty, double price, std::int64_t ts) noexcept
        : side(s), qtyFilled(qty), avgFillPrice(price), timestamp(ts) {}

    // Debug output
    friend std::ostream& operator<<(std::ostream& os, const Trade& t);
};

} // namespace core

#endif // CORE_TRADE_HPP
