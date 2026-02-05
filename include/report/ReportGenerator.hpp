#ifndef REPORT_REPORT_GENERATOR_HPP
#define REPORT_REPORT_GENERATOR_HPP

/*******************************************************************************
 * AUDIT TRAIL AND REGULATORY COMPLIANCE
 *******************************************************************************
 * 
 * The ReportGenerator provides an auditable mapping from:
 *   (microstructure snapshot) -> (chosen policy) -> (trades) -> (equity outcome)
 * 
 * This is critical for both IP value and regulatory defensibility:
 * 
 * 1. IP VALUE:
 *    We can demonstrate that our adaptive routing logic produces measurable
 *    improvements in execution quality. The report provides evidence of:
 *    - When we chose to abort (and avoided losses)
 *    - When we used TWAP vs aggressive execution
 *    - Correlation between microstructure scores and execution outcomes
 * 
 * 2. REGULATORY DEFENSIBILITY:
 *    Algorithmic trading systems must often explain their decision-making
 *    to regulators. This report provides:
 *    - Transparent, inspectable decision criteria
 *    - Post-trade analysis capability
 *    - Justification for execution methods chosen
 * 
 * 3. RESEARCH & OPTIMIZATION:
 *    The CSV export enables backtesting different threshold parameters and
 *    analyzing the effectiveness of the routing logic.
 * 
 ******************************************************************************/

#include "../core/Candle.hpp"
#include "../micro/IMicrostructureAnalyzer.hpp"
#include <string>
#include <vector>
#include <cstdint>

namespace report {

/**
 * @brief Single row in the audit trail report.
 */
struct ReportRow {
    std::int64_t timestamp;
    double closePrice;
    double volatilityBurstScore;
    double liquidityScore;
    double slippageRiskScore;
    std::string chosenPolicy;
    double equityAfter;

    ReportRow(std::int64_t ts, double close, double volBurst, double liq,
              double slip, std::string policy, double equity)
        : timestamp(ts), closePrice(close), volatilityBurstScore(volBurst),
          liquidityScore(liq), slippageRiskScore(slip), 
          chosenPolicy(std::move(policy)), equityAfter(equity) {}
};

/**
 * @brief Generates audit trail reports for simulation runs.
 * 
 * This class accumulates decision data during the simulation and provides
 * multiple output formats:
 * - CSV export for detailed analysis
 * - Console summary for quick results
 * - In-memory storage for programmatic access
 */
class ReportGenerator {
public:
    ReportGenerator() = default;

    /**
     * @brief Log a single simulation step.
     * 
     * @param timestamp Current timestamp
     * @param candle Current market candle
     * @param snapshot Microstructure analysis result
     * @param chosenPolicyName Name of the policy selected by router
     * @param equityAfter Portfolio equity after this step
     */
    void logStep(std::int64_t timestamp,
                 const core::Candle& candle,
                 const micro::MicrostructureSnapshot& snapshot,
                 const std::string& chosenPolicyName,
                 double equityAfter);

    /**
     * @brief Export accumulated report data to CSV file.
     * 
     * CSV format:
     * timestamp,close,volBurst,liquidity,slipRisk,policy,equity
     * 
     * @param filePath Path where CSV should be written
     * @return true if export succeeded, false otherwise
     */
    bool exportCSV(const std::string& filePath) const;

    /**
     * @brief Print summary statistics to console.
     * 
     * Includes:
     * - Total steps logged
     * - Initial and final equity
     * - Policy usage statistics
     * - Min/max/avg microstructure scores
     */
    void printSummary() const;

    // Accessors for programmatic analysis
    [[nodiscard]] const std::vector<ReportRow>& rows() const noexcept { 
        return _rows; 
    }
    [[nodiscard]] std::size_t size() const noexcept { return _rows.size(); }

private:
    std::vector<ReportRow> _rows;
};

} // namespace report

#endif // REPORT_REPORT_GENERATOR_HPP
