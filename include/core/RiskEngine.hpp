#ifndef CORE_RISK_ENGINE_HPP
#define CORE_RISK_ENGINE_HPP

#include "PortfolioManager.hpp"

namespace core {

/**
 * @brief Enforces risk constraints on portfolio state.
 * 
 * This class implements basic risk checks:
 * - Maximum position size limit
 * - Maximum drawdown limit
 * 
 * The SimulationEngine queries this before/after trades to ensure
 * the portfolio stays within acceptable risk bounds.
 */
class RiskEngine {
public:
    /**
     * @brief Construct a new RiskEngine
     * 
     * @param maxPositionQty Maximum absolute position size allowed
     * @param maxDrawdownPct Maximum drawdown from peak as a fraction (e.g., 0.15 = 15%)
     * @param peakEquity Initial peak equity for drawdown calculation
     */
    RiskEngine(double maxPositionQty, double maxDrawdownPct, double peakEquity) noexcept;

    /**
     * @brief Check if current position violates exposure limit.
     * 
     * @param pm PortfolioManager to check
     * @param markPrice Current market price (unused in current logic but available)
     * @return true if position size exceeds limit
     */
    [[nodiscard]] bool violatesExposure(const PortfolioManager& pm, 
                                        double markPrice) const noexcept;

    /**
     * @brief Check if current equity violates drawdown limit.
     * 
     * @param pm PortfolioManager to check
     * @param markPrice Current market price for equity calculation
     * @return true if drawdown from peak exceeds limit
     */
    [[nodiscard]] bool violatesDrawdown(const PortfolioManager& pm, 
                                        double markPrice) noexcept;

    /**
     * @brief Update peak equity if current equity is higher.
     * 
     * @param currentEquity Current total equity
     */
    void updatePeakEquity(double currentEquity) noexcept;

    // Accessors
    [[nodiscard]] double maxPositionQty() const noexcept { return _maxPositionQty; }
    [[nodiscard]] double maxDrawdownPct() const noexcept { return _maxDrawdownPct; }
    [[nodiscard]] double peakEquity() const noexcept { return _peakEquity; }

private:
    double _maxPositionQty;
    double _maxDrawdownPct;
    double _peakEquity;
};

} // namespace core

#endif // CORE_RISK_ENGINE_HPP
