#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>
#include <iomanip>
#include <filesystem>
#include <optional>

namespace fs = std::filesystem;

struct Reading {
    std::string timestamp;
    double voltage;
    double power;
};

std::optional<Reading> parseLine(const std::string& line) {
    if (line.empty()) return std::nullopt;

    std::stringstream ss(line);
    std::string timestamp, voltageText, powerText;

    if (!std::getline(ss, timestamp, ',') ||
        !std::getline(ss, voltageText, ',') ||
        !std::getline(ss, powerText, ',')) {
        return std::nullopt;
    }

    try {
        Reading r;
        r.timestamp = timestamp;
        r.voltage = std::stod(voltageText);
        r.power = std::stod(powerText);
        return r;
    } catch (...) {
        return std::nullopt;
    }
}

std::vector<Reading> readCSV(const std::string& filename) {
    std::vector<Reading> readings;

    if (!fs::exists(filename)) {
        std::cerr << "Error: File not found -> " << filename << "\n";
        return readings;
    }

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file -> " << filename << "\n";
        return readings;
    }

    std::string line;
    std::getline(file, line);

    int skippedRows = 0;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (auto r = parseLine(line)) {
            readings.push_back(*r);
        } else {
            skippedRows++;
        }
    }

    if (skippedRows > 0) {
        std::cerr << "[INFO] Skipped " << skippedRows << " malformed row(s).\n";
    }
    return readings;
}

int main(int argc, char* argv[]) {
    std::string filepath = (argc > 1) ? argv[1] : "data/sample_load.csv";
    if (argc <= 1 && !fs::exists(filepath) && fs::exists("../data/sample_load.csv")) {
        filepath = "../data/sample_load.csv";
    }

    std::vector<Reading> readings = readCSV(filepath);

    if (readings.empty()) {
        std::cerr << "No valid data loaded. Run from the project folder or pass a valid CSV path.\n";
        return 1;
    }

    std::cout << "Loaded " << readings.size() << " readings from " << filepath << "\n";
    std::cout << "First: " << readings.front().timestamp
              << " | " << std::fixed << std::setprecision(1) << readings.front().voltage << " V"
              << " | " << readings.front().power << " kW\n";
    std::cout << "Last : " << readings.back().timestamp
              << " | " << readings.back().voltage << " V"
              << " | " << readings.back().power << " kW\n";

    double peakPower = readings[0].power;
    std::string peakTime = readings[0].timestamp;
    double sumPower = 0.0;
    double sumVoltageSq = 0.0;

    for (size_t i = 0; i < readings.size(); i++) {
        sumPower += readings[i].power;
        sumVoltageSq += readings[i].voltage * readings[i].voltage;

        if (readings[i].power > peakPower) {
            peakPower = readings[i].power;
            peakTime = readings[i].timestamp;
        }
    }

    double avgPower = sumPower / readings.size();
    double rmsVoltage = std::sqrt(sumVoltageSq / readings.size());

    std::cout << "\n=== Summary Metrics ===\n"
              << "  Average Power : " << std::fixed << std::setprecision(2) << avgPower << " kW\n"
              << "  Peak Power    : " << peakPower << " kW at " << peakTime << "\n"
              << "  RMS Voltage   : " << rmsVoltage << " V\n";

    const double MIN_VOLT = 114.0;
    const double MAX_VOLT = 126.0;
    const double MAX_POWER = 100.0;
    int anomalyCount = 0;

    std::cout << "\n=== Anomaly Alerts ===\n";
    for (size_t i = 0; i < readings.size(); i++) {
        const auto& r = readings[i];
        bool lowVolt = r.voltage < MIN_VOLT;
        bool highVolt = r.voltage > MAX_VOLT;
        bool overload = r.power > MAX_POWER;

        if (lowVolt || highVolt || overload) {
            anomalyCount++;
            std::cout << "[ALERT] " << r.timestamp
                      << " | V: " << std::fixed << std::setprecision(1) << r.voltage << " V"
                      << " | P: " << r.power << " kW -> ";
            if (lowVolt) std::cout << "Undervoltage ";
            if (highVolt) std::cout << "Overvoltage ";
            if (overload) std::cout << "Overload ";
            std::cout << "\n";
        }
    }

    std::cout << "Total Anomalies: " << anomalyCount << "\n";
    return 0;
}