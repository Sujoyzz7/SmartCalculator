#include "InputValidator.h"

#include <cctype>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

std::string InputValidator::trim(const std::string& text) {
    size_t start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }

    size_t end = text.size();
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }

    return text.substr(start, end - start);
}

std::string InputValidator::toLower(const std::string& text) {
    std::string result = text;
    for (char& ch : result) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return result;
}

std::string InputValidator::toUpper(const std::string& text) {
    std::string result = text;
    for (char& ch : result) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

std::string InputValidator::readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        if (std::cin.eof()) {
            throw std::runtime_error("End of input stream reached.");
        }
        std::cin.clear();
        return "";
    }
    return line;
}

void InputValidator::ensureFinite(double value, const std::string& context) {
    if (std::isnan(value)) {
        throw std::domain_error(context + " is undefined (NaN).");
    }
    if (std::isinf(value)) {
        throw std::overflow_error(context + " exceeded numeric range (overflow).");
    }
}

double InputValidator::parseDouble(const std::string& input, const std::string& label) {
    const std::string cleaned = trim(input);
    if (cleaned.empty()) {
        throw std::invalid_argument(label + " cannot be empty.");
    }

    size_t idx = 0;
    double value = 0.0;
    try {
        value = std::stod(cleaned, &idx);
    } catch (const std::out_of_range&) {
        throw std::overflow_error(label + " is out of double range.");
    } catch (const std::invalid_argument&) {
        throw std::invalid_argument("Invalid " + toLower(label) + ": '" + cleaned + "'.");
    }

    // Reject trailing non-whitespace characters such as "12abc"
    const std::string trailing = trim(cleaned.substr(idx));
    if (!trailing.empty()) {
        throw std::invalid_argument("Unexpected characters in " + toLower(label) + ": '" + cleaned + "'.");
    }

    ensureFinite(value, label);
    return value;
}

long long InputValidator::parseInt64(const std::string& input, const std::string& label) {
    const std::string cleaned = trim(input);
    if (cleaned.empty()) {
        throw std::invalid_argument(label + " cannot be empty.");
    }

    // Reject decimal points or exponents for strict integer parsing
    for (size_t i = 0; i < cleaned.size(); ++i) {
        const char ch = cleaned[i];
        if (i == 0 && (ch == '+' || ch == '-')) {
            continue;
        }
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            throw std::invalid_argument("Invalid " + toLower(label) + ": '" + cleaned + "'.");
        }
    }

    size_t idx = 0;
    long long value = 0;
    try {
        value = std::stoll(cleaned, &idx, 10);
    } catch (const std::out_of_range&) {
        throw std::overflow_error(label + " is outside 64-bit integer range.");
    } catch (const std::invalid_argument&) {
        throw std::invalid_argument("Invalid " + toLower(label) + ": '" + cleaned + "'.");
    }

    if (idx != cleaned.size()) {
        throw std::invalid_argument("Invalid " + toLower(label) + ": '" + cleaned + "'.");
    }

    return value;
}

double InputValidator::promptDouble(const std::string& prompt, const std::string& label) {
    while (true) {
        const std::string raw = readLine(prompt);
        try {
            return parseDouble(raw, label);
        } catch (const std::exception& ex) {
            std::cout << "[ERROR] " << ex.what() << " Please try again.\n";
        }
    }
}

long long InputValidator::promptInt64(const std::string& prompt, const std::string& label) {
    while (true) {
        const std::string raw = readLine(prompt);
        try {
            return parseInt64(raw, label);
        } catch (const std::exception& ex) {
            std::cout << "[ERROR] " << ex.what() << " Please try again.\n";
        }
    }
}

int InputValidator::promptIntInRange(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        const std::string raw = readLine(prompt);
        try {
            const long long val = parseInt64(raw, "Choice");
            if (val < static_cast<long long>(minVal) || val > static_cast<long long>(maxVal)) {
                std::cout << "[ERROR] Please enter a number between " << minVal << " and " << maxVal << ".\n";
                continue;
            }
            return static_cast<int>(val);
        } catch (const std::exception& ex) {
            std::cout << "[ERROR] " << ex.what() << "\n";
        }
    }
}

bool InputValidator::isValidBaseNumber(const std::string& value, int base, bool allowNegative) {
    const std::string cleaned = trim(value);
    if (cleaned.empty()) {
        return false;
    }

    size_t start = 0;
    if (cleaned[0] == '+' || cleaned[0] == '-') {
        if (cleaned[0] == '-' && !allowNegative) {
            return false;
        }
        start = 1;
        if (start == cleaned.size()) {
            return false;
        }
    }

    // Optional base prefix support (0b/0B, 0o/0O, 0x/0X)
    const std::string lowerPrefix = toLower(cleaned.substr(start, 2));
    if (base == 2 && lowerPrefix == "0b") {
        start += 2;
    } else if (base == 8 && lowerPrefix == "0o") {
        start += 2;
    } else if (base == 16 && lowerPrefix == "0x") {
        start += 2;
    }

    if (start >= cleaned.size()) {
        return false;
    }

    for (size_t i = start; i < cleaned.size(); ++i) {
        const unsigned char ch = static_cast<unsigned char>(cleaned[i]);
        if (base == 2) {
            if (ch != '0' && ch != '1') {
                return false;
            }
        } else if (base == 8) {
            if (ch < '0' || ch > '7') {
                return false;
            }
        } else if (base == 10) {
            if (!std::isdigit(ch)) {
                return false;
            }
        } else if (base == 16) {
            if (!std::isxdigit(ch)) {
                return false;
            }
        } else {
            return false;
        }
    }

    return true;
}
