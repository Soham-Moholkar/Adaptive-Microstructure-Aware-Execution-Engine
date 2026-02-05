#ifndef MICRO_IMICROSTRUCTURE_ANALYZER_HPP
#define MICRO_IMICROSTRUCTURE_ANALYZER_HPP

#include "../core/Candle.hpp"
#include <vector>

namespace micro {

/**
 * @brief Snapshot of current microstructure stress metrics.
 * 
 * These scores quantify the "execution pain" of trading right now:
 * - volatilityBurstScore: How volatile is the market NOW vs recent history?
 * - liquidityScore: How much liquidity is available NOW vs recent history?
 * - slippageRiskScore: How much slippage risk for the intended order size?
 * 
 * All scores are normalized to [0, 1] where higher = worse conditions.
 * 
 * CRITICAL: These metrics form the input to the ExecutionPolicyRouter,
 * which is the patentable core of this system.
 */
struct MicrostructureSnapshot {
    double volatilityBurstScore;  // 0 = calm, 1 = extreme volatility spike
    double liquidityScore;        // 0 = illiquid, 1 = very liquid
    double slippageRiskScore;     // 0 = low risk, 1 = high risk

    MicrostructureSnapshot(double vol = 0.5, double liq = 0.5, double slip = 0.5) noexcept
        : volatilityBurstScore(vol), liquidityScore(liq), slippageRiskScore(slip) {}
};

/**
 * @brief Abstract interface for microstructure analysis.
 * 
 * The analyzer examines recent market data and the intended order size
 * to produce a real-time assessment of execution conditions.
 * 
 * WHY THIS MATTERS:
 * Traditional algo trading focuses on WHEN to trade (price signals).
 * This system adds HOW to trade (execution quality) based on market
 * microstructure stress. This is the novel contribution.
 */
class IMicrostructureAnalyzer {
public:
    virtual ~IMicrostructureAnalyzer() = default;

    /**
     * @brief Analyze current microstructure conditions.
     * 
     * @param recentCandles Recent market history (e.g., last 20-50 candles)
     * @param intendedQty Size of the order we're considering
     * @return MicrostructureSnapshot Current stress metrics
     */
    [[nodiscard]] virtual MicrostructureSnapshot 
    analyze(const std::vector<core::Candle>& recentCandles, 
            double intendedQty) const = 0;
};

} // namespace micro

#endif // MICRO_IMICROSTRUCTURE_ANALYZER_HPP
