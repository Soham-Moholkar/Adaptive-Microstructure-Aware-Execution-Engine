#include "include/core/RiskEngine.hpp"
#include <cmath>

namespace core {

RiskEngine::RiskEngine(double maxPositionQty, double maxDrawdownPct, 
                       double peakEquity) noexcept
    : _maxPositionQty(maxPositionQty), 
      _maxDrawdownPct(maxDrawdownPct),
      _peakEquity(peakEquity) {}

bool RiskEngine::violatesExposure(const PortfolioManager& pm, 
                                  double markPrice) const noexcept {
    (void)markPrice; // Unused in current implementation
    return std::abs(pm.positionQty()) > _maxPositionQty;
}

bool RiskEngine::violatesDrawdown(const PortfolioManager& pm, 
                                  double markPrice) noexcept {
    double currentEquity = pm.totalEquity(markPrice);
    
    // Update peak if we've reached a new high
    if (currentEquity > _peakEquity) {
        _peakEquity = currentEquity;
        return false; // Can't have drawdown at a new peak
    }
    
    // Calculate drawdown from peak
    double drawdown = (_peakEquity - currentEquity) / _peakEquity;
    return drawdown > _maxDrawdownPct;
}

void RiskEngine::updatePeakEquity(double currentEquity) noexcept {
    if (currentEquity > _peakEquity) {
        _peakEquity = currentEquity;
    }
}

} // namespace core
