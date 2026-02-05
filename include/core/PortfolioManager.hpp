#ifndef CORE_PORTFOLIO_MANAGER_HPP
#define CORE_PORTFOLIO_MANAGER_HPP

#include "Trade.hpp"
#include <vector>

namespace core {

/**
 * @brief Manages portfolio state: cash, position, realized/unrealized PnL.
 * 
 * This class is responsible for accounting. It tracks:
 * - Cash balance
 * - Current position quantity (positive = long, negative = short, zero = flat)
 * - Average cost basis
 * - Realized PnL from closed trades
 * 
 * IMPORTANT: This class uses private members and const getters to enforce
 * encapsulation. External code cannot corrupt portfolio state directly.
 */
class PortfolioManager {
public:
    /**
     * @brief Construct a new PortfolioManager
     * 
     * @param startingCash Initial cash balance
     */
    explicit PortfolioManager(double startingCash) noexcept;

    /**
     * @brief Apply a list of trades to update portfolio state.
     * 
     * For BUY trades: decreases cash, increases position qty, updates avg cost
     * For SELL trades: increases cash, decreases position qty, realizes PnL
     * 
     * @param trades Vector of Trade objects to apply
     */
    void applyTrades(const std::vector<Trade>& trades) noexcept;

    // State accessors
    [[nodiscard]] double cash() const noexcept { return _cash; }
    [[nodiscard]] double positionQty() const noexcept { return _qty; }
    [[nodiscard]] double avgCost() const noexcept { return _avgCost; }
    [[nodiscard]] double realizedPnL() const noexcept { return _realizedPnL; }

    /**
     * @brief Calculate unrealized PnL based on current mark price.
     * 
     * @param markPrice Current market price for position valuation
     * @return Unrealized profit/loss
     */
    [[nodiscard]] double unrealizedPnL(double markPrice) const noexcept;

    /**
     * @brief Calculate total equity (cash + realized + unrealized PnL).
     * 
     * @param markPrice Current market price for position valuation
     * @return Total portfolio equity
     */
    [[nodiscard]] double totalEquity(double markPrice) const noexcept;

private:
    double _cash;         // Available cash
    double _qty;          // Current position size (signed: + = long, - = short)
    double _avgCost;      // Average entry price (weighted)
    double _realizedPnL;  // Cumulative realized profit/loss
};

} // namespace core

#endif // CORE_PORTFOLIO_MANAGER_HPP
