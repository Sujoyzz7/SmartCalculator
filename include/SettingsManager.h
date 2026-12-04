#ifndef SMART_CALCULATOR_SETTINGS_MANAGER_H
#define SMART_CALCULATOR_SETTINGS_MANAGER_H

#include "ScientificCalculator.h"
#include <string>

enum class NumberFormatMode {
    Standard,
    Fixed,
    Scientific
};

struct CalculatorSettings {
    int precision = 6;
    AngleMode angleMode = AngleMode::Degrees;
    bool colorEnabled = true;
    NumberFormatMode numberFormat = NumberFormatMode::Standard;
};

class SettingsManager {
public:
    static constexpr int kMinPrecision = 0;
    static constexpr int kMaxPrecision = 15;

    explicit SettingsManager(const std::string& filePath = "data/settings.txt");

    const CalculatorSettings& getSettings() const;
    CalculatorSettings& getMutableSettings();

    void setPrecision(int precision);
    void setAngleMode(AngleMode mode);
    void setColorEnabled(bool enabled);
    void setNumberFormat(NumberFormatMode format);

    void resetToDefaults();
    bool loadFromFile();
    bool saveToFile() const;

    static std::string formatToString(NumberFormatMode mode);
    static NumberFormatMode stringToFormat(const std::string& text);

private:
    std::string filePath_;
    CalculatorSettings settings_;
};

#endif // SMART_CALCULATOR_SETTINGS_MANAGER_H
