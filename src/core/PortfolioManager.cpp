#include "include/core/PortfolioManager.hpp"
#include <cmath>

namespace core {

PortfolioManager::PortfolioManager(double startingCash) noexcept
    : _cash(startingCash), _qty(0.0), _avgCost(0.0), _realizedPnL(0.0) {}

void PortfolioManager::applyTrades(const std::vector<Trade>& trades) noexcept {
    for (const auto& trade : trades) {
        if (trade.side == Side::BUY) {
            // Buying: decrease cash, increase position
            double cost = trade.qtyFilled * trade.avgFillPrice;
            _cash -= cost;
            
            // Update weighted average cost
            if (_qty > 0.0) {
                // Adding to existing long position
                _avgCost = (_avgCost * _qty + cost) / (_qty + trade.qtyFilled);
            } else {
                // Opening new position
                _avgCost = trade.avgFillPrice;
            }
            
            _qty += trade.qtyFilled;
            
        } else { // SELL
            // Selling: increase cash, decrease position
            double proceeds = trade.qtyFilled * trade.avgFillPrice;
            _cash += proceeds;
            
            // Realize PnL for the quantity being sold
            if (_qty > 0.0 && _avgCost > 0.0) {
                double pnlPerUnit = trade.avgFillPrice - _avgCost;
                _realizedPnL += pnlPerUnit * trade.qtyFilled;
            }
            
            _qty -= trade.qtyFilled;
            
            // If position is closed, reset avg cost
            if (std::abs(_qty) < 1e-6) {
                _qty = 0.0;
                _avgCost = 0.0;
            }
        }
    }
}

double PortfolioManager::unrealizedPnL(double markPrice) const noexcept {
    if (_qty > 0.0 && _avgCost > 0.0) {
        return (markPrice - _avgCost) * _qty;
    }
    return 0.0;
}

double PortfolioManager::totalEquity(double markPrice) const noexcept {
    return _cash + _realizedPnL + unrealizedPnL(markPrice);
}

} // namespace core
