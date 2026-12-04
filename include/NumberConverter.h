#ifndef SMART_CALCULATOR_NUMBER_CONVERTER_H
#define SMART_CALCULATOR_NUMBER_CONVERTER_H

#include <string>

class NumberConverter {
public:
    // Decimal -> target base
    std::string decimalToBinary(long long decimal) const;
    std::string decimalToOctal(long long decimal) const;
    std::string decimalToHexadecimal(long long decimal, bool uppercase = true) const;

    // Source base -> Decimal
    long long binaryToDecimal(const std::string& binary) const;
    long long octalToDecimal(const std::string& octal) const;
    long long hexadecimalToDecimal(const std::string& hex) const;

    // General conversion between bases 2, 8, 10, and 16
    std::string convertBase(const std::string& value, int fromBase, int toBase, bool uppercase = true) const;
};

#endif // SMART_CALCULATOR_NUMBER_CONVERTER_H
