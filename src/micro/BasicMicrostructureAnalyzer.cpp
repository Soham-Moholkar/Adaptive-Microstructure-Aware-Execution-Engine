#include "include/micro/BasicMicrostructureAnalyzer.hpp"
#include <algorithm>
#include <numeric>

namespace micro {

BasicMicrostructureAnalyzer::BasicMicrostructureAnalyzer(std::size_t minHistory) noexcept
    : _minHistory(minHistory) {}

MicrostructureSnapshot BasicMicrostructureAnalyzer::analyze(
    const std::vector<core::Candle>& recentCandles, 
    double intendedQty) const {
    
    // If insufficient history, return conservative default scores
    if (recentCandles.size() < _minHistory) {
        return MicrostructureSnapshot(
            0.6,  // Moderate volatility burst score (conservative)
            0.5,  // Medium liquidity score
            0.6   // Moderate slippage risk (conservative)
        );
    }
    
    // Get current candle (most recent)
    const auto& currentCandle = recentCandles.back();
    
    // Calculate average range over recent history (excluding current)
    double avgRange = 0.0;
    for (std::size_t i = 0; i < recentCandles.size() - 1; ++i) {
        avgRange += recentCandles[i].range();
    }
    avgRange /= static_cast<double>(recentCandles.size() - 1);
    
    // Calculate average volume over recent history (excluding current)
    double avgVolume = 0.0;
    for (std::size_t i = 0; i < recentCandles.size() - 1; ++i) {
        avgVolume += recentCandles[i].volume();
    }
    avgVolume /= static_cast<double>(recentCandles.size() - 1);
    
    // 1. Volatility Burst Score
    // Higher if current range is large relative to average
    double volatilityBurstScore = 0.0;
    if (avgRange > 1e-6) {
        volatilityBurstScore = currentCandle.range() / avgRange;
    } else {
        volatilityBurstScore = 0.5; // Default if no range data
    }
    volatilityBurstScore = clamp01(volatilityBurstScore);
    
    // 2. Liquidity Score
    // Higher if current volume is high relative to average
    double liquidityScore = 0.0;
    if (avgVolume > 1e-6) {
        liquidityScore = currentCandle.volume() / avgVolume;
    } else {
        liquidityScore = 0.5; // Default if no volume data
    }
    liquidityScore = clamp01(liquidityScore);
    
    // 3. Slippage Risk Score
    // Higher if intended order size is large relative to current volume
    double slippageRiskScore = 0.0;
    if (currentCandle.volume() > 1e-6) {
        slippageRiskScore = intendedQty / currentCandle.volume();
    } else {
        slippageRiskScore = 0.8; // High risk if no volume
    }
    slippageRiskScore = clamp01(slippageRiskScore);
    
    return MicrostructureSnapshot(volatilityBurstScore, liquidityScore, slippageRiskScore);
}

double BasicMicrostructureAnalyzer::clamp01(double value) const noexcept {
    return std::max(0.0, std::min(1.0, value));
}

} // namespace micro
