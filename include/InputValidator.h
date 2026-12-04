#ifndef SMART_CALCULATOR_INPUT_VALIDATOR_H
#define SMART_CALCULATOR_INPUT_VALIDATOR_H

#include <string>

class InputValidator {
public:
    // Removes leading and trailing ASCII whitespace
    static std::string trim(const std::string& text);

    // Converts string to lowercase ASCII
    static std::string toLower(const std::string& text);

    // Converts string to uppercase ASCII
    static std::string toUpper(const std::string& text);

    // Reads a full line from standard input safely
    static std::string readLine(const std::string& prompt);

    // Parses a finite double; throws std::invalid_argument if invalid or non-finite
    static double parseDouble(const std::string& input, const std::string& label = "Number");

    // Parses a signed 64-bit integer; throws std::invalid_argument if invalid
    static long long parseInt64(const std::string& input, const std::string& label = "Integer");

    // Prompts until a valid double is entered
    static double promptDouble(const std::string& prompt, const std::string& label = "Number");

    // Prompts until a valid int64 is entered
    static long long promptInt64(const std::string& prompt, const std::string& label = "Integer");

    // Prompts until an integer within [minVal, maxVal] is entered
    static int promptIntInRange(const std::string& prompt, int minVal, int maxVal);

    // Validates base-specific string representations (optional leading '-' for signed bases)
    static bool isValidBaseNumber(const std::string& value, int base, bool allowNegative = true);

    // Throws std::domain_error if value is NaN or infinite
    static void ensureFinite(double value, const std::string& context = "Calculation result");
};

#endif // SMART_CALCULATOR_INPUT_VALIDATOR_H
