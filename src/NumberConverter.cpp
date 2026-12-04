#include "NumberConverter.h"
#include "InputValidator.h"

#include <algorithm>
#include <cctype>
#include <limits>
#include <stdexcept>

namespace {

std::string stripSignAndPrefix(const std::string& raw, int base, bool& isNegative) {
    std::string s = InputValidator::trim(raw);
    isNegative = false;

    if (!s.empty() && (s[0] == '+' || s[0] == '-')) {
        isNegative = (s[0] == '-');
        s.erase(0, 1);
    }

    const std::string lower = InputValidator::toLower(s.substr(0, 2));
    if ((base == 2 && lower == "0b") ||
        (base == 8 && lower == "0o") ||
        (base == 16 && lower == "0x")) {
        s.erase(0, 2);
    }

    size_t firstNonZero = 0;
    while (firstNonZero + 1 < s.size() && s[firstNonZero] == '0') {
        ++firstNonZero;
    }
    s = s.substr(firstNonZero);

    if (s == "0") {
        isNegative = false;
    }
    return s;
}

} // namespace

std::string NumberConverter::decimalToBinary(long long decimal) const {
    if (decimal == 0) {
        return "0";
    }

    const bool negative = (decimal < 0);
    unsigned long long mag = negative
        ? (static_cast<unsigned long long>(-(decimal + 1)) + 1ULL)
        : static_cast<unsigned long long>(decimal);

    std::string bits;
    while (mag > 0) {
        bits.push_back((mag & 1ULL) ? '1' : '0');
        mag >>= 1ULL;
    }
    if (negative) {
        bits.push_back('-');
    }
    std::reverse(bits.begin(), bits.end());
    return bits;
}

std::string NumberConverter::decimalToOctal(long long decimal) const {
    if (decimal == 0) {
        return "0";
    }

    const bool negative = (decimal < 0);
    unsigned long long mag = negative
        ? (static_cast<unsigned long long>(-(decimal + 1)) + 1ULL)
        : static_cast<unsigned long long>(decimal);

    std::string oct;
    while (mag > 0) {
        oct.push_back(static_cast<char>('0' + (mag & 7ULL)));
        mag >>= 3ULL;
    }
    if (negative) {
        oct.push_back('-');
    }
    std::reverse(oct.begin(), oct.end());
    return oct;
}

std::string NumberConverter::decimalToHexadecimal(long long decimal, bool uppercase) const {
    if (decimal == 0) {
        return "0";
    }

    const bool negative = (decimal < 0);
    unsigned long long mag = negative
        ? (static_cast<unsigned long long>(-(decimal + 1)) + 1ULL)
        : static_cast<unsigned long long>(decimal);

    const char* digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
    std::string hex;
    while (mag > 0) {
        hex.push_back(digits[mag & 15ULL]);
        mag >>= 4ULL;
    }
    if (negative) {
        hex.push_back('-');
    }
    std::reverse(hex.begin(), hex.end());
    return hex;
}

long long NumberConverter::binaryToDecimal(const std::string& binary) const {
    if (!InputValidator::isValidBaseNumber(binary, 2, true)) {
        throw std::invalid_argument("Invalid binary number: '" + binary + "'.");
    }

    bool negative = false;
    const std::string digits = stripSignAndPrefix(binary, 2, negative);

    unsigned long long acc = 0;
    for (char ch : digits) {
        const unsigned long long bit = static_cast<unsigned long long>(ch - '0');
        if (acc > (std::numeric_limits<unsigned long long>::max() - bit) / 2ULL) {
            throw std::overflow_error("Binary value exceeds supported integer range.");
        }
        acc = acc * 2ULL + bit;
    }

    if (!negative) {
        if (acc > static_cast<unsigned long long>(std::numeric_limits<long long>::max())) {
            throw std::overflow_error("Binary value exceeds signed 64-bit integer maximum.");
        }
        return static_cast<long long>(acc);
    }

    const unsigned long long maxNeg = static_cast<unsigned long long>(std::numeric_limits<long long>::max()) + 1ULL;
    if (acc > maxNeg) {
        throw std::overflow_error("Negative binary value exceeds signed 64-bit integer minimum.");
    }
    if (acc == maxNeg) {
        return std::numeric_limits<long long>::min();
    }
    return -static_cast<long long>(acc);
}

long long NumberConverter::octalToDecimal(const std::string& octal) const {
    if (!InputValidator::isValidBaseNumber(octal, 8, true)) {
        throw std::invalid_argument("Invalid octal number: '" + octal + "'.");
    }

    bool negative = false;
    const std::string digits = stripSignAndPrefix(octal, 8, negative);

    unsigned long long acc = 0;
    for (char ch : digits) {
        const unsigned long long d = static_cast<unsigned long long>(ch - '0');
        if (acc > (std::numeric_limits<unsigned long long>::max() - d) / 8ULL) {
            throw std::overflow_error("Octal value exceeds supported integer range.");
        }
        acc = acc * 8ULL + d;
    }

    if (!negative) {
        if (acc > static_cast<unsigned long long>(std::numeric_limits<long long>::max())) {
            throw std::overflow_error("Octal value exceeds signed 64-bit integer maximum.");
        }
        return static_cast<long long>(acc);
    }

    const unsigned long long maxNeg = static_cast<unsigned long long>(std::numeric_limits<long long>::max()) + 1ULL;
    if (acc > maxNeg) {
        throw std::overflow_error("Negative octal value exceeds signed 64-bit integer minimum.");
    }
    if (acc == maxNeg) {
        return std::numeric_limits<long long>::min();
    }
    return -static_cast<long long>(acc);
}

long long NumberConverter::hexadecimalToDecimal(const std::string& hex) const {
    if (!InputValidator::isValidBaseNumber(hex, 16, true)) {
        throw std::invalid_argument("Invalid hexadecimal number: '" + hex + "'.");
    }

    bool negative = false;
    const std::string digits = stripSignAndPrefix(hex, 16, negative);

    unsigned long long acc = 0;
    for (char ch : digits) {
        const unsigned char uch = static_cast<unsigned char>(ch);
        unsigned long long d = 0;
        if (std::isdigit(uch)) {
            d = static_cast<unsigned long long>(ch - '0');
        } else {
            d = 10ULL + static_cast<unsigned long long>(std::tolower(uch) - 'a');
        }

        if (acc > (std::numeric_limits<unsigned long long>::max() - d) / 16ULL) {
            throw std::overflow_error("Hexadecimal value exceeds supported integer range.");
        }
        acc = acc * 16ULL + d;
    }

    if (!negative) {
        if (acc > static_cast<unsigned long long>(std::numeric_limits<long long>::max())) {
            throw std::overflow_error("Hexadecimal value exceeds signed 64-bit integer maximum.");
        }
        return static_cast<long long>(acc);
    }

    const unsigned long long maxNeg = static_cast<unsigned long long>(std::numeric_limits<long long>::max()) + 1ULL;
    if (acc > maxNeg) {
        throw std::overflow_error("Negative hexadecimal value exceeds signed 64-bit integer minimum.");
    }
    if (acc == maxNeg) {
        return std::numeric_limits<long long>::min();
    }
    return -static_cast<long long>(acc);
}

std::string NumberConverter::convertBase(const std::string& value, int fromBase, int toBase, bool uppercase) const {
    long long decValue = 0;
    if (fromBase == 2) {
        decValue = binaryToDecimal(value);
    } else if (fromBase == 8) {
        decValue = octalToDecimal(value);
    } else if (fromBase == 10) {
        decValue = InputValidator::parseInt64(value, "Decimal number");
    } else if (fromBase == 16) {
        decValue = hexadecimalToDecimal(value);
    } else {
        throw std::invalid_argument("Unsupported source base. Use 2, 8, 10, or 16.");
    }

    if (toBase == 2) {
        return decimalToBinary(decValue);
    }
    if (toBase == 8) {
        return decimalToOctal(decValue);
    }
    if (toBase == 10) {
        return std::to_string(decValue);
    }
    if (toBase == 16) {
        return decimalToHexadecimal(decValue, uppercase);
    }

    throw std::invalid_argument("Unsupported target base. Use 2, 8, 10, or 16.");
}
