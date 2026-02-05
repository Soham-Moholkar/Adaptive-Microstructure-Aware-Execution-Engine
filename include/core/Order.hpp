#ifndef CORE_ORDER_HPP
#define CORE_ORDER_HPP

#include <optional>

namespace core {

/**
 * @brief Represents the side of an order or trade.
 */
enum class Side {
    BUY,
    SELL
};

/**
 * @brief Represents an order intent that needs to be executed.
 * 
 * This is a simple struct describing WHAT we want to do.
 * The ExecutionPolicy will decide HOW to fill it.
 */
struct Order {
    Side side;
    double qty;
    std::optional<double> limitPrice;  // For future use; currently unused

    Order(Side s, double q, std::optional<double> limit = std::nullopt) noexcept
        : side(s), qty(q), limitPrice(limit) {}
};

} // namespace core

#endif // CORE_ORDER_HPP
