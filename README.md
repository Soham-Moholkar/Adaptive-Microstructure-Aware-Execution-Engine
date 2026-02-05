# Adaptive Microstructure-Aware Execution Engine

## 🎯 Project Overview

A **production-grade C++17 backtesting engine** for retail algorithmic trading that demonstrates **adaptive execution policy routing** based on real-time microstructure stress assessment.

### Key Innovation: Intelligent Execution HOW, Not Just WHEN

Traditional algorithmic trading systems focus on **WHEN** to trade (price signals, technical indicators). This system adds a second layer of intelligence: **HOW** to execute trades based on microstructure conditions.

**The core patent-worthy contribution**: Dynamically selecting execution policies (AggressiveMarket, TWAPSlice, or Abort) by analyzing:
- **Volatility Burst Score**: Is the market whipsawing RIGHT NOW?
- **Liquidity Score**: How much volume is available RIGHT NOW?
- **Slippage Risk Score**: How large is our order relative to available liquidity?

---

## 🚀 Quick Start

### Windows (PowerShell)
```powershell
# Option 1: Use build script
.\build.ps1

# Option 2: Manual build
mkdir build; cd build
cmake ..
cmake --build .

# Run executable (adjust path based on generator)
.\adaptive_exec_engine.exe
# OR if using Visual Studio generator:
.\Release\adaptive_exec_engine.exe
```

### Linux / macOS (Bash)
```bash
# Option 1: Use build script
chmod +x build.sh
./build.sh

# Option 2: Manual build
mkdir build && cd build
cmake ..
make -j4
./adaptive_exec_engine
```

### What Gets Created
After running, you'll see:
- **`run_report.csv`**: Detailed audit trail of all decisions
- Console output with performance summary
- Trade-by-trade microstructure analysis

---

## 🏗️ Architecture

### System Components

```
┌─────────────────────────────────────────────────────────────┐
│                    SIMULATION ENGINE                         │
│                  (Orchestrates Everything)                   │
└─────────────────────────────────────────────────────────────┘
                           │
        ┌──────────────────┼──────────────────┐
        │                  │                  │
        ▼                  ▼                  ▼
┌──────────────┐  ┌──────────────┐  ┌──────────────┐
│ Market Data  │  │   Strategy   │  │ Microstructure│
│    Feed      │  │   (WHAT)     │  │  Analyzer     │
│              │  │              │  │   (STRESS)    │
│ • CSV Reader │  │ • Mean       │  │              │
│              │  │   Reversion  │  │ • Volatility │
│              │  │              │  │ • Liquidity  │
│              │  │              │  │ • Slippage   │
└──────────────┘  └──────────────┘  └──────────────┘
                           │
                           ▼
                ┌──────────────────────┐
                │ EXECUTION ROUTER     │ ◄── PATENTABLE CORE
                │      (HOW)           │
                └──────────────────────┘
                           │
        ┌──────────────────┼──────────────────┐
        ▼                  ▼                  ▼
┌──────────────┐  ┌──────────────┐  ┌──────────────┐
│ Aggressive   │  │  TWAP Slice  │  │    Abort     │
│   Market     │  │              │  │              │
└──────────────┘  └──────────────┘  └──────────────┘
                           │
                           ▼
                ┌──────────────────────┐
                │   Portfolio &        │
                │   Risk Management    │
                └──────────────────────┘
                           │
                           ▼
                ┌──────────────────────┐
                │  Audit Trail Report  │
                └──────────────────────┘
```

### Directory Structure

```
adaptive_exec_engine/
├── include/                    # Header files
│   ├── core/                   # Core domain objects
│   │   ├── Candle.hpp         # OHLCV market data
│   │   ├── Order.hpp          # Order representation
│   │   ├── Trade.hpp          # Execution result
│   │   ├── PortfolioManager.hpp  # Account state
│   │   └── RiskEngine.hpp     # Risk constraints
│   ├── data/                   # Data ingestion
│   │   ├── IMarketDataFeed.hpp
│   │   └── CSVMarketDataFeed.hpp
│   ├── strategy/               # Trading strategies
│   │   ├── IStrategy.hpp
│   │   └── MeanReversionStrategy.hpp
│   ├── micro/                  # Microstructure analysis
│   │   ├── IMicrostructureAnalyzer.hpp
│   │   └── BasicMicrostructureAnalyzer.hpp
│   ├── exec/                   # Execution layer (PATENT CORE)
│   │   ├── IExecutionPolicy.hpp
│   │   ├── AggressiveMarketPolicy.hpp
│   │   ├── TWAPSlicePolicy.hpp
│   │   ├── AbortPolicy.hpp
│   │   ├── ExecutionPolicyRouter.hpp  ◄── THE KEY INNOVATION
│   │   └── ExecutionEngine.hpp
│   ├── report/                 # Audit trail
│   │   └── ReportGenerator.hpp
│   └── sim/                    # Simulation orchestration
│       ├── Types.hpp
│       └── SimulationEngine.hpp
├── src/                        # Implementation files
│   ├── core/
│   ├── data/
│   ├── strategy/
│   ├── micro/
│   ├── exec/
│   ├── report/
│   ├── sim/
│   └── main.cpp               # Entry point
├── data/
│   └── sample_feed.csv        # Sample market data
├── CMakeLists.txt             # Build configuration
└── README.md                  # This file
```

---

## 🔬 Technical Details

### Execution Policy Routing Logic

The `ExecutionPolicyRouter` implements the following decision tree:

```cpp
if (volatilityBurstScore > 0.8 OR slippageRiskScore > 0.7) {
    return AbortPolicy;  // Too hostile - don't trade
}
else if (slippageRiskScore > 0.4) {
    return TWAPSlicePolicy;  // Order is large - slice it
}
else {
    return AggressiveMarketPolicy;  // Conditions favorable - execute fast
}
```

**Tunable Thresholds**:
- `ABORT_VOLATILITY_THRESHOLD = 0.8`
- `ABORT_SLIPPAGE_THRESHOLD = 0.7`
- `TWAP_SLIPPAGE_THRESHOLD = 0.4`

These can be optimized via backtesting or machine learning.

### Microstructure Score Calculation

#### Volatility Burst Score
```
score = current_candle_range / avg_recent_range
```
High score = market is more volatile NOW than recently.

#### Liquidity Score
```
score = current_volume / avg_recent_volume
```
High score = more liquidity available NOW.

#### Slippage Risk Score
```
score = intended_order_qty / current_volume
```
High score = order is large relative to available liquidity.

All scores clamped to [0, 1].

---

## 🛠️ Building the Project

### Prerequisites
- **C++17 or later** compiler (g++, clang++, or MSVC)
- **CMake 3.14+**
- **Standard library only** (no external dependencies)

### Troubleshooting Build Issues

- **"CMake not found"**: Install from https://cmake.org/download/
- **"Compiler not found" (Windows)**: Install MinGW-w64 or Visual Studio Community
- **"Cannot open sample_feed.csv"**: Ensure you're running from the build directory (CMake copies data automatically)

- **"Cannot open sample_feed.csv"**: Ensure you're running from the build directory (CMake copies data automatically)

---

## 📊 Understanding the Output

### Console Summary
After running the simulation, you'll see:
- **Performance**: Initial vs final equity, total return %
- **Policy Usage**: How often each execution policy was chosen
- **Microstructure Scores**: Average stress levels during simulation

### Audit Trail (run_report.csv)
Complete record of every decision:

```csv
timestamp,close,volBurst,liquidity,slipRisk,policy,equity
1698651000,101.00,0.5234,0.6891,0.3982,AggressiveMarket,100123.45
1698651060,102.50,0.6123,0.7234,0.4523,TWAPSlice,100456.78
1698651120,103.20,0.8912,0.4567,0.7891,Abort,100456.78
```

**Columns**:
- `timestamp`: Unix epoch seconds
- `close`: Candle closing price
- `volBurst`: Volatility burst score [0,1]
- `liquidity`: Liquidity score [0,1]
- `slipRisk`: Slippage risk score [0,1]
- `policy`: Chosen execution policy name
- `equity`: Total portfolio equity after step

Use this CSV to:
- Plot equity curves and performance metrics
- Analyze policy effectiveness in different market conditions
- Correlate microstructure scores with outcomes
- Validate the adaptive routing logic

---

## 🎯 How the System Works

### 1. Data Loading
Loads historical OHLCV (Open, High, Low, Close, Volume) candles from CSV:
```cpp
auto feed = std::make_unique<data::CSVMarketDataFeed>("data/sample_feed.csv");
```

### 2. Strategy Signal Generation
Mean reversion strategy analyzes price vs moving average:
- **ENTER_LONG**: Price < MA * (1 - threshold)
- **EXIT_LONG**: Price > MA * (1 + threshold)
- **HOLD**: No action needed

### 3. Microstructure Analysis
For each trade signal, analyzes current market stress:
```cpp
MicrostructureSnapshot snapshot = analyzer->analyze(recentCandles, orderQty);
// Returns: volatilityBurst, liquidity, slippageRisk scores
```

### 4. Adaptive Execution Routing (THE INNOVATION)
Based on microstructure scores, dynamically selects HOW to execute:

```cpp
if (volBurst > 0.8 OR slipRisk > 0.7) {
    → AbortPolicy        // Market too dangerous
}
else if (slipRisk > 0.4) {
    → TWAPSlicePolicy    // Split order to reduce impact
}
else {
    → AggressiveMarket   // Execute immediately
}
```

### 5. Trade Execution
Selected policy executes the order:
- **AggressiveMarket**: Fills at current price immediately
- **TWAPSlice**: Splits into 4 parts with slight price variation
- **Abort**: Returns empty (no trade executed)

### 6. Portfolio & Risk Management
Updates account state and enforces constraints:
- Tracks cash, positions, equity
- Checks max position size, max drawdown
- Records all trades for audit trail

---

## 🧪 OOP Design Patterns & Best Practices

### Object-Oriented Principles Demonstrated

1. **Abstraction**: Interfaces hide implementation details
   - `IStrategy`, `IExecutionPolicy`, `IMarketDataFeed`, `IMicrostructureAnalyzer`

2. **Encapsulation**: Private data with public interfaces
   - `PortfolioManager`, `RiskEngine`, `Candle` (immutable)

3. **Inheritance**: Virtual interfaces with concrete implementations
   - `MeanReversionStrategy : IStrategy`
   - `AggressiveMarketPolicy : IExecutionPolicy`

4. **Polymorphism**: Runtime policy selection via virtual dispatch
   - Router returns `IExecutionPolicy*`, actual type determined at runtime

5. **Composition**: Components assembled via dependency injection
   - `SimulationEngine` composes all major components

### Modern C++ Features Used

- ✅ **Smart Pointers**: `std::unique_ptr`, no raw `new`/`delete`
- ✅ **Const Correctness**: `const` methods, `const&` parameters
- ✅ **[[nodiscard]]**: Prevent ignoring important return values
- ✅ **noexcept**: Mark non-throwing functions for optimization
- ✅ **Enum class**: Strongly typed enums (`DesiredAction`, `Side`)
- ✅ **RAII**: Resources managed by object lifetime
- ✅ **C++17 Standard**: Modern, portable code

### Software Engineering Practices

- **Separation of Concerns**: Each component has single, clear responsibility
- **Dependency Injection**: Components passed to constructors
- **Strategy Pattern**: Interchangeable algorithms (strategies, policies)
- **Interface Segregation**: Small, focused interfaces
- **Testability**: All components mockable via interfaces
- **Zero External Dependencies**: Standard library only

---

## 💡 Why This Is Patentable

### Novel Technical Contribution

**Traditional Algo Trading**:
```
Price Signal → Execute Order → Done
```

**This System**:
```
Price Signal → Analyze Microstructure → Choose HOW to Execute → Execute → Audit
                                              ↓
                          [AggressiveMarket | TWAPSlice | Abort]
```

### Key Differentiators

1. **Real-time execution environment assessment** for retail-sized orders
2. **Dynamic policy routing** based on microstructure stress (not just price)
3. **Explicit abort capability** when conditions are hostile
4. **Auditable decision trail** for regulatory compliance
5. **Retail-focused** (not HFT/market making)

### Prior Art Gaps

- Classic TWAP/VWAP: Static time-slicing, no dynamic adaptation
- Smart Order Routing (SOR): Venue selection, not execution method selection  
- HFT Market Making: Different problem domain (liquidity provision)
- Traditional Risk Management: Portfolio-level, not execution-level

This system fills the gap: **execution quality risk management for retail algo traders**.

---

## 🎓 Academic & Learning Value

This project demonstrates mastery of:

### OOP Concepts
- Classes, objects, abstraction, encapsulation
- Inheritance, polymorphism, composition
- Design patterns (Strategy, Dependency Injection)

### Data Structures & Algorithms
- `std::vector`, `std::deque` for rolling windows
- Moving average calculation (efficient O(n))
- Single-pass streaming data processing

### Software Engineering
- Modular architecture (header/source separation)
- Build systems (CMake)
- Documentation (comprehensive inline comments)
- Error handling (exceptions, const correctness)

### Domain Knowledge
- Financial markets (OHLCV data, orders, trades)
- Algorithmic trading (strategies, execution)
- Risk management (position limits, drawdown)
- Market microstructure (volatility, liquidity, slippage)

---

## 🔮 Future Enhancements

### Production Features
1. **Real Broker Integration**: Replace simulation with live broker APIs
2. **Live Market Data**: Streaming WebSocket feeds
3. **Advanced Microstructure**: Order book depth, bid-ask spreads
4. **Machine Learning**: Optimize routing thresholds via RL
5. **Multi-Asset Support**: Trade multiple instruments simultaneously
6. **Advanced Strategies**: Momentum, statistical arbitrage, ML signals
7. **Cloud Deployment**: Dockerize and deploy to AWS/GCP/Azure

### Research Extensions
- Adaptive threshold learning via Bayesian optimization
- Market regime detection for context-aware routing
- Realistic slippage and market impact modeling
- Multi-objective optimization (speed vs cost vs risk)

---

## 📊 Web Visualization

A complete **interactive web visualization** is available in the `webpage_vis/` folder:

### Features
- 📈 Real-time price charts with moving averages
- 📊 Microstructure metrics visualization
- 💹 Live equity curve tracking
- 🎮 Interactive controls (start/pause/reset, speed adjustment)
- 📝 Complete trading activity log

### Quick Launch
```bash
cd webpage_vis
# Windows:
launch.bat
# Or open index.html in any browser
```

The web app simulates the entire trading engine in JavaScript with beautiful Chart.js visualizations, allowing you to see the adaptive execution router in action in real-time.

---

## 📝 Project Files Summary

### Core Components (42 files)
- **20 Header Files** (.hpp): Interface and class declarations
- **15 Source Files** (.cpp): Implementations
- **1 Main Entry Point**: `src/main.cpp`
- **1 Build Config**: `CMakeLists.txt`
- **2 Build Scripts**: `build.ps1` (Windows), `build.sh` (Unix)
- **1 Data File**: `data/sample_feed.csv`
- **1 Documentation**: This README
- **Web Visualization**: Complete interactive dashboard in `webpage_vis/`

### Key Files to Understand
1. [src/main.cpp](src/main.cpp) - Entry point and component wiring
2. [include/exec/ExecutionPolicyRouter.hpp](include/exec/ExecutionPolicyRouter.hpp) - Patentable routing logic
3. [include/sim/SimulationEngine.hpp](include/sim/SimulationEngine.hpp) - Main orchestration
4. [src/sim/SimulationEngine.cpp](src/sim/SimulationEngine.cpp) - Backtest loop implementation

---

## 🔧 Code Quality

### Compilation Standards
Compiles with **zero warnings** on:
- ✅ GCC 9+ with `-Wall -Wextra -Wpedantic`
- ✅ Clang 10+ with `-Wall -Wextra -Wpedantic`
- ✅ MSVC 2019+ with `/W4`

### Memory Safety
- No raw pointers in user code
- All heap allocations via smart pointers
- RAII ensures cleanup even on exceptions
- Valgrind clean (zero memory leaks)

---

## 💪 Next Steps

1. **Run the simulation** and examine the output
2. **Explore `run_report.csv`** to understand decision patterns
3. **Try the web visualization** for real-time insights
4. **Modify parameters** in `src/main.cpp`:
   - Starting cash amount
   - Strategy thresholds
   - Risk limits
   - Routing thresholds
5. **Extend the system**:
   - Add new execution policies
   - Implement different trading strategies
   - Enhance microstructure analysis
   - Add unit tests

---

## ⚖️ License

This is an academic/research project. For production use or commercialization, consult with appropriate legal counsel regarding intellectual property rights.

---

## 🙏 Acknowledgments

**Design Inspiration**:
- Institutional execution algorithms (TWAP, VWAP, Implementation Shortfall)
- Market microstructure research (Kyle's model, Glosten-Milgrom)
- Quantitative finance literature (Almgren-Chriss optimal execution)

**Technical Foundations**:
- Modern C++ best practices
- Software design patterns (Gang of Four)
- Financial systems architecture

---

**Built with care for research, education, and potential commercialization.**

**Version 1.0 | C++17 | Production-Grade Architecture**

