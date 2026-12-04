#include "SettingsManager.h"
#include "InputValidator.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace fs = std::filesystem;

SettingsManager::SettingsManager(const std::string& filePath) : filePath_(filePath) {}

const CalculatorSettings& SettingsManager::getSettings() const {
    return settings_;
}

CalculatorSettings& SettingsManager::getMutableSettings() {
    return settings_;
}

void SettingsManager::setPrecision(int precision) {
    if (precision < kMinPrecision || precision > kMaxPrecision) {
        throw std::out_of_range("Precision must be between 0 and 15.");
    }
    settings_.precision = precision;
}

void SettingsManager::setAngleMode(AngleMode mode) {
    settings_.angleMode = mode;
}

void SettingsManager::setColorEnabled(bool enabled) {
    settings_.colorEnabled = enabled;
}

void SettingsManager::setNumberFormat(NumberFormatMode format) {
    settings_.numberFormat = format;
}

void SettingsManager::resetToDefaults() {
    settings_ = CalculatorSettings{};
}

std::string SettingsManager::formatToString(NumberFormatMode mode) {
    switch (mode) {
        case NumberFormatMode::Fixed:
            return "fixed";
        case NumberFormatMode::Scientific:
            return "scientific";
        case NumberFormatMode::Standard:
        default:
            return "standard";
    }
}

NumberFormatMode SettingsManager::stringToFormat(const std::string& text) {
    const std::string lower = InputValidator::toLower(InputValidator::trim(text));
    if (lower == "fixed") {
        return NumberFormatMode::Fixed;
    }
    if (lower == "scientific") {
        return NumberFormatMode::Scientific;
    }
    return NumberFormatMode::Standard;
}

bool SettingsManager::loadFromFile() {
    resetToDefaults();

    const fs::path path(filePath_);
    if (!fs::exists(path)) {
        return saveToFile();
    }

    std::ifstream in(filePath_);
    if (!in.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(in, line)) {
        const std::string cleaned = InputValidator::trim(line);
        if (cleaned.empty() || cleaned[0] == '#') {
            continue;
        }

        const size_t eqPos = cleaned.find('=');
        if (eqPos == std::string::npos) {
            continue;
        }

        const std::string key = InputValidator::toLower(InputValidator::trim(cleaned.substr(0, eqPos)));
        const std::string val = InputValidator::trim(cleaned.substr(eqPos + 1));

        try {
            if (key == "precision") {
                const int p = static_cast<int>(InputValidator::parseInt64(val, "Precision"));
                if (p >= kMinPrecision && p <= kMaxPrecision) {
                    settings_.precision = p;
                }
            } else if (key == "angle_mode") {
                const std::string upper = InputValidator::toUpper(val);
                if (upper == "RAD" || upper == "RADIANS") {
                    settings_.angleMode = AngleMode::Radians;
                } else {
                    settings_.angleMode = AngleMode::Degrees;
                }
            } else if (key == "color_enabled") {
                const std::string lowerVal = InputValidator::toLower(val);
                settings_.colorEnabled = (lowerVal == "1" || lowerVal == "true" || lowerVal == "on" || lowerVal == "yes");
            } else if (key == "number_format") {
                settings_.numberFormat = stringToFormat(val);
            }
        } catch (...) {
            // Keep safe defaults for malformed setting lines
        }
    }

    return true;
}

bool SettingsManager::saveToFile() const {
    const fs::path path(filePath_);
    if (path.has_parent_path()) {
        std::error_code ec;
        fs::create_directories(path.parent_path(), ec);
    }

    std::ofstream out(filePath_, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out << "precision=" << settings_.precision << "\n";
    out << "angle_mode=" << (settings_.angleMode == AngleMode::Degrees ? "DEG" : "RAD") << "\n";
    out << "color_enabled=" << (settings_.colorEnabled ? "1" : "0") << "\n";
    out << "number_format=" << formatToString(settings_.numberFormat) << "\n";
    return static_cast<bool>(out);
}
