#include "include/report/ReportGenerator.hpp"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <map>

namespace report {

void ReportGenerator::logStep(std::int64_t timestamp,
                              const core::Candle& candle,
                              const micro::MicrostructureSnapshot& snapshot,
                              const std::string& chosenPolicyName,
                              double equityAfter) {
    _rows.emplace_back(
        timestamp,
        candle.close(),
        snapshot.volatilityBurstScore,
        snapshot.liquidityScore,
        snapshot.slippageRiskScore,
        chosenPolicyName,
        equityAfter
    );
}

bool ReportGenerator::exportCSV(const std::string& filePath) const {
    std::ofstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Failed to open report file: " << filePath << std::endl;
        return false;
    }
    
    // Write header
    file << "timestamp,close,volBurst,liquidity,slipRisk,policy,equity\n";
    
    // Write data rows
    for (const auto& row : _rows) {
        file << row.timestamp << ","
             << std::fixed << std::setprecision(2) << row.closePrice << ","
             << std::fixed << std::setprecision(4) << row.volatilityBurstScore << ","
             << std::fixed << std::setprecision(4) << row.liquidityScore << ","
             << std::fixed << std::setprecision(4) << row.slippageRiskScore << ","
             << row.chosenPolicy << ","
             << std::fixed << std::setprecision(2) << row.equityAfter << "\n";
    }
    
    file.close();
    return true;
}

void ReportGenerator::printSummary() const {
    if (_rows.empty()) {
        std::cout << "\n=== SIMULATION REPORT ===\n";
        std::cout << "No data recorded.\n";
        return;
    }
    
    // Calculate statistics
    double initialEquity = _rows.front().equityAfter;
    double finalEquity = _rows.back().equityAfter;
    double totalReturn = finalEquity - initialEquity;
    double returnPct = (totalReturn / initialEquity) * 100.0;
    
    // Policy usage counts
    std::map<std::string, int> policyCounts;
    for (const auto& row : _rows) {
        if (!row.chosenPolicy.empty()) {
            policyCounts[row.chosenPolicy]++;
        }
    }
    
    // Microstructure score statistics
    double avgVolBurst = 0.0, avgLiquidity = 0.0, avgSlipRisk = 0.0;
    double maxVolBurst = 0.0, maxLiquidity = 0.0, maxSlipRisk = 0.0;
    double minVolBurst = 1.0, minLiquidity = 1.0, minSlipRisk = 1.0;
    
    for (const auto& row : _rows) {
        avgVolBurst += row.volatilityBurstScore;
        avgLiquidity += row.liquidityScore;
        avgSlipRisk += row.slippageRiskScore;
        
        maxVolBurst = std::max(maxVolBurst, row.volatilityBurstScore);
        maxLiquidity = std::max(maxLiquidity, row.liquidityScore);
        maxSlipRisk = std::max(maxSlipRisk, row.slippageRiskScore);
        
        minVolBurst = std::min(minVolBurst, row.volatilityBurstScore);
        minLiquidity = std::min(minLiquidity, row.liquidityScore);
        minSlipRisk = std::min(minSlipRisk, row.slippageRiskScore);
    }
    
    std::size_t count = _rows.size();
    avgVolBurst /= count;
    avgLiquidity /= count;
    avgSlipRisk /= count;
    
    // Print summary
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "SIMULATION SUMMARY\n";
    std::cout << std::string(60, '=') << "\n\n";
    
    std::cout << "Total Steps: " << count << "\n\n";
    
    std::cout << "PERFORMANCE:\n";
    std::cout << "  Initial Equity: " << std::fixed << std::setprecision(2) 
              << initialEquity << "\n";
    std::cout << "  Final Equity:   " << std::fixed << std::setprecision(2) 
              << finalEquity << "\n";
    std::cout << "  Total Return:   " << std::fixed << std::setprecision(2) 
              << totalReturn << " (" << returnPct << "%)\n\n";
    
    std::cout << "POLICY USAGE:\n";
    for (const auto& [policy, count] : policyCounts) {
        double pct = (static_cast<double>(count) / _rows.size()) * 100.0;
        std::cout << "  " << std::left << std::setw(20) << policy << ": " 
                  << count << " (" << std::fixed << std::setprecision(1) 
                  << pct << "%)\n";
    }
    
    std::cout << "\nMICROSTRUCTURE SCORES:\n";
    std::cout << "  Volatility Burst: avg=" << std::fixed << std::setprecision(3) 
              << avgVolBurst << ", min=" << minVolBurst << ", max=" << maxVolBurst << "\n";
    std::cout << "  Liquidity:        avg=" << std::fixed << std::setprecision(3) 
              << avgLiquidity << ", min=" << minLiquidity << ", max=" << maxLiquidity << "\n";
    std::cout << "  Slippage Risk:    avg=" << std::fixed << std::setprecision(3) 
              << avgSlipRisk << ", min=" << minSlipRisk << ", max=" << maxSlipRisk << "\n";
    
    std::cout << "\n" << std::string(60, '=') << "\n\n";
}

} // namespace report
