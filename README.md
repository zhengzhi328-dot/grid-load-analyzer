# Grid Load Analyzer CLI (C++17)

A modular C++17 command-line utility that parses 24-hour power grid voltage and load CSV logs, calculates RMS voltage and power metrics, and detects voltage and overload anomalies.

## Features
- Modular CSV parsing (`readCSV()` + `parseLine()`) using `std::optional` and `try-catch` to skip malformed rows safely.
- Path validation with `std::filesystem` and optional CLI file path argument (`argv[1]`).
- Calculates **Average Power (kW)**, **Peak Power (kW)** with timestamp, and **RMS Voltage (V)**.
- Flags **Undervoltage** (< 114.0 V), **Overvoltage** (> 126.0 V), and **Overload** (> 100.0 kW) events.

## Build & Run
```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp -o analyzer
./analyzer data/sample_load.csv
```
