#ifndef MICRO_BASIC_MICROSTRUCTURE_ANALYZER_HPP
#define MICRO_BASIC_MICROSTRUCTURE_ANALYZER_HPP

#include "IMicrostructureAnalyzer.hpp"

namespace micro {

/**
 * @brief Baseline implementation of microstructure analysis.
 * 
 * This implementation uses simple heuristics to estimate execution stress:
 * 
 * 1. Volatility Burst Score:
 *    - Compare current candle range to average recent range
 *    - Higher = more volatile NOW relative to recent history
 * 
 * 2. Liquidity Score:
 *    - Compare current volume to average recent volume
 *    - Higher = more liquid NOW (more volume available)
 * 
 * 3. Slippage Risk Score:
 *    - Compare intended order size to current volume
 *    - Higher = order size is large relative to available liquidity
 * 
 * All scores are clamped to [0, 1] for consistent interpretation.
 * 
 * FUTURE WORK: Production systems might use order book depth,
 * bid-ask spreads, market impact models, etc. This is a baseline.
 */
class BasicMicrostructureAnalyzer : public IMicrostructureAnalyzer {
public:
    /**
     * @brief Construct a new BasicMicrostructureAnalyzer
     * 
     * @param minHistory Minimum candles needed for reliable analysis
     */
    explicit BasicMicrostructureAnalyzer(std::size_t minHistory = 5) noexcept;

    [[nodiscard]] MicrostructureSnapshot 
    analyze(const std::vector<core::Candle>& recentCandles, 
            double intendedQty) const override;

private:
    std::size_t _minHistory;

    [[nodiscard]] double clamp01(double value) const noexcept;
};

} // namespace micro

#endif // MICRO_BASIC_MICROSTRUCTURE_ANALYZER_HPP
