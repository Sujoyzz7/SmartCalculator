#include "UserInterface.h"
#include "InputValidator.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

#if defined(_WIN32)
#define NOMINMAX
#include <windows.h>
#endif

namespace {
constexpr const char* kReset = "\033[0m";
constexpr const char* kCyan = "\033[1;36m";
constexpr const char* kGreen = "\033[1;32m";
constexpr const char* kYellow = "\033[1;33m";
constexpr const char* kRed = "\033[1;31m";
constexpr const char* kBlue = "\033[1;34m";
constexpr const char* kBold = "\033[1m";
} // namespace

UserInterface::UserInterface(Calculator& calc,
                             ScientificCalculator& sciCalc,
                             PercentageCalculator& pctCalc,
                             NumberConverter& converter,
                             HistoryManager& history,
                             SettingsManager& settings)
    : calc_(calc),
      sciCalc_(sciCalc),
      pctCalc_(pctCalc),
      converter_(converter),
      history_(history),
      settings_(settings) {
    enableWindowsAnsiColors();
    sciCalc_.setAngleMode(settings_.getSettings().angleMode);
}

void UserInterface::enableWindowsAnsiColors() const {
#if defined(_WIN32)
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

std::string UserInterface::colorize(const std::string& text, const std::string& ansiCode) const {
    if (!settings_.getSettings().colorEnabled) {
        return text;
    }
    return std::string(ansiCode) + text + kReset;
}

void UserInterface::printInfo(const std::string& msg) const {
    std::cout << colorize("[INFO] ", kBlue) << msg << "\n";
}

void UserInterface::printSuccess(const std::string& msg) const {
    std::cout << colorize("[SUCCESS] ", kGreen) << msg << "\n";
}

void UserInterface::printWarning(const std::string& msg) const {
    std::cout << colorize("[WARNING] ", kYellow) << msg << "\n";
}

void UserInterface::printError(const std::string& msg) const {
    std::cout << colorize("[ERROR] ", kRed) << msg << "\n";
}

std::string UserInterface::formatNumber(double value) const {
    const auto& cfg = settings_.getSettings();
    std::ostringstream oss;

    if (cfg.numberFormat == NumberFormatMode::Fixed) {
        oss << std::fixed << std::setprecision(cfg.precision) << value;
    } else if (cfg.numberFormat == NumberFormatMode::Scientific) {
        oss << std::scientific << std::setprecision(cfg.precision) << value;
    } else {
        oss << std::defaultfloat << std::setprecision(cfg.precision) << value;
    }

    return oss.str();
}

void UserInterface::pauseForEnter() const {
    InputValidator::readLine("\nPress Enter to continue...");
}

void UserInterface::printBanner() const {
    const auto& cfg = settings_.getSettings();
    const std::string angleStr = (cfg.angleMode == AngleMode::Degrees) ? "DEG" : "RAD";
    const std::string fmtStr = SettingsManager::formatToString(cfg.numberFormat);

    std::cout << "\n";
    std::cout << colorize("============================================================\n", kCyan);
    std::cout << colorize("   ____                       _      ____      _            \n", kCyan);
    std::cout << colorize("  / ___| _ __ ___   __ _ _ __| |_   / ___|__ _| | ___       \n", kCyan);
    std::cout << colorize("  \\___ \\| '_ ` _ \\ / _` | '__| __| | |   / _` | |/ __|      \n", kCyan);
    std::cout << colorize("   ___) | | | | | | (_| | |  | |_  | |__| (_| | | (__       \n", kCyan);
    std::cout << colorize("  |____/|_| |_| |_|\\__,_|_|   \\__|  \\____\\__,_|_|\\___|      \n", kCyan);
    std::cout << colorize("============================================================\n", kCyan);
    std::cout << "  Mode: " << colorize(angleStr, kYellow)
              << " | Precision: " << colorize(std::to_string(cfg.precision), kYellow)
              << " | Format: " << colorize(fmtStr, kYellow) << "\n";
    std::cout << colorize("------------------------------------------------------------\n", kCyan);
}

void UserInterface::printMainMenu() const {
    std::cout << colorize("Welcome to Smart Calculator!\n", kBold);
    std::cout << "  [1] Basic Calculator\n";
    std::cout << "  [2] Scientific Calculator\n";
    std::cout << "  [3] Percentage Calculator\n";
    std::cout << "  [4] Power & Root Calculator\n";
    std::cout << "  [5] Number System Converter\n";
    std::cout << "  [6] Calculation History\n";
    std::cout << "  [7] Calculator Settings\n";
    std::cout << "  [8] About Application\n";
    std::cout << "  [0] Exit\n";
    std::cout << colorize("------------------------------------------------------------\n", kCyan);
}

void UserInterface::run() {
    while (true) {
        printBanner();
        printMainMenu();

        const int choice = InputValidator::promptIntInRange("Select an option [0-8]: ", 0, 8);
        std::cout << "\n";

        try {
            switch (choice) {
                case 1:
                    handleBasicMenu();
                    break;
                case 2:
                    handleScientificMenu();
                    break;
                case 3:
                    handlePercentageMenu();
                    break;
                case 4:
                    handlePowerRootMenu();
                    break;
                case 5:
                    handleConverterMenu();
                    break;
                case 6:
                    handleHistoryMenu();
                    break;
                case 7:
                    handleSettingsMenu();
                    break;
                case 8:
                    handleAboutScreen();
                    break;
                case 0:
                    printInfo("Saving session state and exiting Smart Calculator. Goodbye!");
                    return;
                default:
                    printError("Invalid menu selection.");
                    break;
            }
        } catch (const std::exception& ex) {
            printError(ex.what());
            pauseForEnter();
        }
    }
}

void UserInterface::handleBasicMenu() {
    while (true) {
        std::cout << colorize("--- Basic Calculator ---\n", kCyan);
        std::cout << "  [1] Addition (+)\n";
        std::cout << "  [2] Subtraction (-)\n";
        std::cout << "  [3] Multiplication (*)\n";
        std::cout << "  [4] Division (/)\n";
        std::cout << "  [5] Modulus (%)\n";
        std::cout << "  [0] Back to Main Menu\n";

        const int op = InputValidator::promptIntInRange("Choose operation [0-5]: ", 0, 5);
        if (op == 0) {
            return;
        }

        const double a = InputValidator::promptDouble("Enter first number: ", "First number");
        const double b = InputValidator::promptDouble("Enter second number: ", "Second number");

        try {
            double res = 0.0;
            std::string sym;
            if (op == 1) {
                res = calc_.add(a, b);
                sym = "+";
            } else if (op == 2) {
                res = calc_.subtract(a, b);
                sym = "-";
            } else if (op == 3) {
                res = calc_.multiply(a, b);
                sym = "*";
            } else if (op == 4) {
                res = calc_.divide(a, b);
                sym = "/";
            } else {
                res = calc_.modulus(a, b);
                sym = "%";
            }

            const std::string expr = formatNumber(a) + " " + sym + " " + formatNumber(b);
            const std::string formattedRes = formatNumber(res);
            std::cout << colorize("Result: ", kGreen) << expr << " = " << formattedRes << "\n";
            history_.addEntry(expr, formattedRes);
        } catch (const std::exception& ex) {
            printError(ex.what());
        }

        pauseForEnter();
    }
}

void UserInterface::handleScientificMenu() {
    while (true) {
        std::cout << colorize("--- Scientific Calculator (" + sciCalc_.angleModeLabel() + ") ---\n", kCyan);
        std::cout << "  [1] Sine (sin)          [8]  Natural Log (ln)\n";
        std::cout << "  [2] Cosine (cos)        [9]  Exponential (e^x)\n";
        std::cout << "  [3] Tangent (tan)       [10] Factorial (n!)\n";
        std::cout << "  [4] Arc Sine (asin)     [11] Absolute Value (|x|)\n";
        std::cout << "  [5] Arc Cosine (acos)   [12] Round (round)\n";
        std::cout << "  [6] Arc Tangent (atan)  [13] Ceiling / Floor\n";
        std::cout << "  [7] Log Base-10 (log10) [14] Switch DEG / RAD Mode\n";
        std::cout << "  [0] Back to Main Menu\n";

        const int op = InputValidator::promptIntInRange("Choose function [0-14]: ", 0, 14);
        if (op == 0) {
            return;
        }

        if (op == 14) {
            const AngleMode nextMode = (sciCalc_.getAngleMode() == AngleMode::Degrees)
                ? AngleMode::Radians
                : AngleMode::Degrees;
            sciCalc_.setAngleMode(nextMode);
            settings_.setAngleMode(nextMode);
            settings_.saveToFile();
            printSuccess("Angle mode switched to " + sciCalc_.angleModeLabel() + ".");
            pauseForEnter();
            continue;
        }

        try {
            std::string expr;
            std::string formattedRes;

            if (op == 10) {
                const long long nLong = InputValidator::promptInt64("Enter non-negative integer n (0..20): ", "n");
                if (nLong < static_cast<long long>(std::numeric_limits<int>::min()) ||
                    nLong > static_cast<long long>(std::numeric_limits<int>::max())) {
                    printError("Integer out of range for factorial.");
                    pauseForEnter();
                    continue;
                }
                const int n = static_cast<int>(nLong);
                const unsigned long long fact = sciCalc_.factorial(n);
                expr = std::to_string(n) + "!";
                formattedRes = std::to_string(fact);
            } else if (op == 13) {
                const double x = InputValidator::promptDouble("Enter number x: ", "Input x");
                const double cVal = sciCalc_.ceilValue(x);
                const double fVal = sciCalc_.floorValue(x);
                std::cout << colorize("Ceiling: ", kGreen) << formatNumber(cVal) << "\n";
                std::cout << colorize("Floor:   ", kGreen) << formatNumber(fVal) << "\n";
                history_.addEntry("ceil/floor(" + formatNumber(x) + ")",
                                  "ceil=" + formatNumber(cVal) + ", floor=" + formatNumber(fVal));
                pauseForEnter();
                continue;
            } else {
                const double x = InputValidator::promptDouble("Enter value x: ", "Input x");
                double res = 0.0;
                const std::string modeTag = sciCalc_.angleModeLabel();

                switch (op) {
                    case 1:
                        res = sciCalc_.sine(x);
                        expr = "sin(" + formatNumber(x) + " " + modeTag + ")";
                        break;
                    case 2:
                        res = sciCalc_.cosine(x);
                        expr = "cos(" + formatNumber(x) + " " + modeTag + ")";
                        break;
                    case 3:
                        res = sciCalc_.tangent(x);
                        expr = "tan(" + formatNumber(x) + " " + modeTag + ")";
                        break;
                    case 4:
                        res = sciCalc_.arcSine(x);
                        expr = "asin(" + formatNumber(x) + ") [" + modeTag + "]";
                        break;
                    case 5:
                        res = sciCalc_.arcCosine(x);
                        expr = "acos(" + formatNumber(x) + ") [" + modeTag + "]";
                        break;
                    case 6:
                        res = sciCalc_.arcTangent(x);
                        expr = "atan(" + formatNumber(x) + ") [" + modeTag + "]";
                        break;
                    case 7:
                        res = sciCalc_.logBase10(x);
                        expr = "log10(" + formatNumber(x) + ")";
                        break;
                    case 8:
                        res = sciCalc_.naturalLog(x);
                        expr = "ln(" + formatNumber(x) + ")";
                        break;
                    case 9:
                        res = sciCalc_.exponential(x);
                        expr = "e^(" + formatNumber(x) + ")";
                        break;
                    case 11:
                        res = sciCalc_.absoluteValue(x);
                        expr = "|" + formatNumber(x) + "|";
                        break;
                    case 12:
                        res = sciCalc_.roundValue(x);
                        expr = "round(" + formatNumber(x) + ")";
                        break;
                    default:
                        break;
                }
                formattedRes = formatNumber(res);
            }

            std::cout << colorize("Result: ", kGreen) << expr << " = " << formattedRes << "\n";
            history_.addEntry(expr, formattedRes);
        } catch (const std::exception& ex) {
            printError(ex.what());
        }

        pauseForEnter();
    }
}

void UserInterface::handlePercentageMenu() {
    while (true) {
        std::cout << colorize("--- Percentage Calculator ---\n", kCyan);
        std::cout << "  [1] X% of Y\n";
        std::cout << "  [2] Percentage Increase\n";
        std::cout << "  [3] Percentage Decrease\n";
        std::cout << "  [4] Percentage Difference\n";
        std::cout << "  [5] Discount & Final Price\n";
        std::cout << "  [6] Tax / VAT Calculation\n";
        std::cout << "  [0] Back to Main Menu\n";

        const int op = InputValidator::promptIntInRange("Choose option [0-6]: ", 0, 6);
        if (op == 0) {
            return;
        }

        try {
            if (op == 1) {
                const double pct = InputValidator::promptDouble("Enter percentage (%): ", "Percentage");
                const double val = InputValidator::promptDouble("Enter base value: ", "Base value");
                const double res = pctCalc_.percentageOf(pct, val);
                const std::string expr = formatNumber(pct) + "% of " + formatNumber(val);
                const std::string fRes = formatNumber(res);
                std::cout << colorize("Result: ", kGreen) << expr << " = " << fRes << "\n";
                history_.addEntry(expr, fRes);
            } else if (op == 2) {
                const double oldV = InputValidator::promptDouble("Enter original value: ", "Original value");
                const double newV = InputValidator::promptDouble("Enter new value: ", "New value");
                const double inc = pctCalc_.percentageIncrease(oldV, newV);
                const std::string expr = "Increase from " + formatNumber(oldV) + " to " + formatNumber(newV);
                const std::string fRes = formatNumber(inc) + "%";
                std::cout << colorize("Percentage Increase: ", kGreen) << fRes << "\n";
                history_.addEntry(expr, fRes);
            } else if (op == 3) {
                const double oldV = InputValidator::promptDouble("Enter original value: ", "Original value");
                const double newV = InputValidator::promptDouble("Enter new value: ", "New value");
                const double dec = pctCalc_.percentageDecrease(oldV, newV);
                const std::string expr = "Decrease from " + formatNumber(oldV) + " to " + formatNumber(newV);
                const std::string fRes = formatNumber(dec) + "%";
                std::cout << colorize("Percentage Decrease: ", kGreen) << fRes << "\n";
                history_.addEntry(expr, fRes);
            } else if (op == 4) {
                const double a = InputValidator::promptDouble("Enter first value: ", "First value");
                const double b = InputValidator::promptDouble("Enter second value: ", "Second value");
                const double diff = pctCalc_.percentageDifference(a, b);
                const std::string expr = "Diff% between " + formatNumber(a) + " and " + formatNumber(b);
                const std::string fRes = formatNumber(diff) + "%";
                std::cout << colorize("Percentage Difference: ", kGreen) << fRes << "\n";
                history_.addEntry(expr, fRes);
            } else if (op == 5) {
                const double orig = InputValidator::promptDouble("Original price: ", "Original price");
                const double disc = InputValidator::promptDouble("Discount (%): ", "Discount percentage");
                const DiscountResult dr = pctCalc_.calculateDiscount(orig, disc);
                std::cout << "  Original price : " << formatNumber(dr.originalPrice) << "\n";
                std::cout << "  Discount (" << formatNumber(dr.discountPercent) << "%): -"
                          << formatNumber(dr.discountAmount) << "\n";
                std::cout << colorize("  Final price    : ", kGreen) << formatNumber(dr.finalPrice) << "\n";
                history_.addEntry(formatNumber(dr.discountPercent) + "% discount on " + formatNumber(dr.originalPrice),
                                  formatNumber(dr.finalPrice));
            } else if (op == 6) {
                const double baseAmt = InputValidator::promptDouble("Base amount: ", "Base amount");
                const double taxPct = InputValidator::promptDouble("Tax / VAT (%): ", "Tax percentage");
                const TaxResult tr = pctCalc_.calculateTax(baseAmt, taxPct);
                std::cout << "  Base amount    : " << formatNumber(tr.baseAmount) << "\n";
                std::cout << "  Tax/VAT (" << formatNumber(tr.taxPercent) << "%): +"
                          << formatNumber(tr.taxAmount) << "\n";
                std::cout << colorize("  Total amount   : ", kGreen) << formatNumber(tr.totalAmount) << "\n";
                history_.addEntry(formatNumber(tr.taxPercent) + "% tax on " + formatNumber(tr.baseAmount),
                                  formatNumber(tr.totalAmount));
            }
        } catch (const std::exception& ex) {
            printError(ex.what());
        }

        pauseForEnter();
    }
}

void UserInterface::handlePowerRootMenu() {
    while (true) {
        std::cout << colorize("--- Power & Root Calculator ---\n", kCyan);
        std::cout << "  [1] Square (x^2)\n";
        std::cout << "  [2] Cube (x^3)\n";
        std::cout << "  [3] General Power (x^y)\n";
        std::cout << "  [4] Square Root (sqrt(x))\n";
        std::cout << "  [5] Cube Root (cbrt(x))\n";
        std::cout << "  [6] Nth Root (n-th root of x)\n";
        std::cout << "  [0] Back to Main Menu\n";

        const int op = InputValidator::promptIntInRange("Choose option [0-6]: ", 0, 6);
        if (op == 0) {
            return;
        }

        try {
            std::string expr;
            double res = 0.0;

            if (op == 1) {
                const double x = InputValidator::promptDouble("Enter x: ", "x");
                res = calc_.square(x);
                expr = "(" + formatNumber(x) + ")^2";
            } else if (op == 2) {
                const double x = InputValidator::promptDouble("Enter x: ", "x");
                res = calc_.cube(x);
                expr = "(" + formatNumber(x) + ")^3";
            } else if (op == 3) {
                const double x = InputValidator::promptDouble("Enter base x: ", "Base x");
                const double y = InputValidator::promptDouble("Enter exponent y: ", "Exponent y");
                res = calc_.power(x, y);
                expr = "(" + formatNumber(x) + ")^(" + formatNumber(y) + ")";
            } else if (op == 4) {
                const double x = InputValidator::promptDouble("Enter x: ", "x");
                res = calc_.squareRoot(x);
                expr = "sqrt(" + formatNumber(x) + ")";
            } else if (op == 5) {
                const double x = InputValidator::promptDouble("Enter x: ", "x");
                res = calc_.cubeRoot(x);
                expr = "cbrt(" + formatNumber(x) + ")";
            } else if (op == 6) {
                const double x = InputValidator::promptDouble("Enter radicand x: ", "Radicand x");
                const double n = InputValidator::promptDouble("Enter root degree n: ", "Degree n");
                res = calc_.nthRoot(x, n);
                expr = "root_" + formatNumber(n) + "(" + formatNumber(x) + ")";
            }

            const std::string fRes = formatNumber(res);
            std::cout << colorize("Result: ", kGreen) << expr << " = " << fRes << "\n";
            history_.addEntry(expr, fRes);
        } catch (const std::exception& ex) {
            printError(ex.what());
        }

        pauseForEnter();
    }
}

void UserInterface::handleConverterMenu() {
    while (true) {
        std::cout << colorize("--- Number System Converter ---\n", kCyan);
        std::cout << "  [1] Decimal -> Binary\n";
        std::cout << "  [2] Binary -> Decimal\n";
        std::cout << "  [3] Decimal -> Hexadecimal\n";
        std::cout << "  [4] Hexadecimal -> Decimal\n";
        std::cout << "  [5] Decimal -> Octal\n";
        std::cout << "  [6] Octal -> Decimal\n";
        std::cout << "  [7] Custom Base Conversion (2, 8, 10, 16)\n";
        std::cout << "  [0] Back to Main Menu\n";

        const int op = InputValidator::promptIntInRange("Choose conversion [0-7]: ", 0, 7);
        if (op == 0) {
            return;
        }

        try {
            std::string expr;
            std::string output;

            if (op == 1) {
                const long long dec = InputValidator::promptInt64("Enter decimal integer: ", "Decimal");
                output = converter_.decimalToBinary(dec);
                expr = "DEC " + std::to_string(dec) + " -> BIN";
            } else if (op == 2) {
                const std::string bin = InputValidator::readLine("Enter binary value: ");
                const long long dec = converter_.binaryToDecimal(bin);
                output = std::to_string(dec);
                expr = "BIN " + InputValidator::trim(bin) + " -> DEC";
            } else if (op == 3) {
                const long long dec = InputValidator::promptInt64("Enter decimal integer: ", "Decimal");
                output = converter_.decimalToHexadecimal(dec, true);
                expr = "DEC " + std::to_string(dec) + " -> HEX";
            } else if (op == 4) {
                const std::string hex = InputValidator::readLine("Enter hexadecimal value: ");
                const long long dec = converter_.hexadecimalToDecimal(hex);
                output = std::to_string(dec);
                expr = "HEX " + InputValidator::trim(hex) + " -> DEC";
            } else if (op == 5) {
                const long long dec = InputValidator::promptInt64("Enter decimal integer: ", "Decimal");
                output = converter_.decimalToOctal(dec);
                expr = "DEC " + std::to_string(dec) + " -> OCT";
            } else if (op == 6) {
                const std::string oct = InputValidator::readLine("Enter octal value: ");
                const long long dec = converter_.octalToDecimal(oct);
                output = std::to_string(dec);
                expr = "OCT " + InputValidator::trim(oct) + " -> DEC";
            } else {
                const int fromBase = static_cast<int>(
                    InputValidator::promptInt64("From base (2, 8, 10, 16): ", "Source base"));
                const int toBase = static_cast<int>(
                    InputValidator::promptInt64("To base (2, 8, 10, 16): ", "Target base"));
                const std::string val = InputValidator::readLine("Enter value to convert: ");
                output = converter_.convertBase(val, fromBase, toBase, true);
                expr = "Base(" + std::to_string(fromBase) + ") " + InputValidator::trim(val) +
                       " -> Base(" + std::to_string(toBase) + ")";
            }

            std::cout << colorize("Converted Value: ", kGreen) << output << "\n";
            history_.addEntry(expr, output);
        } catch (const std::exception& ex) {
            printError(ex.what());
        }

        pauseForEnter();
    }
}

void UserInterface::handleHistoryMenu() {
    while (true) {
        std::cout << colorize("--- Calculation History ---\n", kCyan);
        std::cout << "  [1] View All History\n";
        std::cout << "  [2] Search History\n";
        std::cout << "  [3] Clear History\n";
        std::cout << "  [0] Back to Main Menu\n";

        const int op = InputValidator::promptIntInRange("Choose option [0-3]: ", 0, 3);
        if (op == 0) {
            return;
        }

        if (op == 1) {
            const auto& items = history_.getEntries();
            if (items.empty()) {
                printWarning("Calculation history is currently empty.");
            } else {
                std::cout << "\n";
                for (size_t i = 0; i < items.size(); ++i) {
                    std::cout << "[" << items[i].timestamp << "]\n";
                    std::cout << "  " << items[i].expression << " = " << items[i].result << "\n";
                }
            }
            pauseForEnter();
        } else if (op == 2) {
            const std::string kw = InputValidator::readLine("Enter search keyword: ");
            const std::vector<HistoryEntry> matches = history_.search(kw);
            if (matches.empty()) {
                printWarning("No matching history entries found.");
            } else {
                std::cout << "\n";
                for (const auto& m : matches) {
                    std::cout << "[" << m.timestamp << "]\n";
                    std::cout << "  " << m.expression << " = " << m.result << "\n";
                }
            }
            pauseForEnter();
        } else if (op == 3) {
            const std::string confirm = InputValidator::toLower(
                InputValidator::trim(InputValidator::readLine("Are you sure you want to clear all history? (y/n): ")));
            if (confirm == "y" || confirm == "yes") {
                history_.clearHistory();
                printSuccess("Calculation history cleared.");
            } else {
                printInfo("History deletion cancelled.");
            }
            pauseForEnter();
        }
    }
}

void UserInterface::handleSettingsMenu() {
    while (true) {
        const auto& cfg = settings_.getSettings();
        std::cout << colorize("--- Calculator Settings ---\n", kCyan);
        std::cout << "  [1] Change Decimal Precision (Current: " << cfg.precision << ")\n";
        std::cout << "  [2] Toggle Angle Mode (Current: " << sciCalc_.angleModeLabel() << ")\n";
        std::cout << "  [3] Toggle Colored Output (Current: " << (cfg.colorEnabled ? "ON" : "OFF") << ")\n";
        std::cout << "  [4] Change Number Formatting (Current: " << SettingsManager::formatToString(cfg.numberFormat) << ")\n";
        std::cout << "  [5] Clear Calculation History\n";
        std::cout << "  [6] Reset Settings to Defaults\n";
        std::cout << "  [0] Back to Main Menu\n";

        const int op = InputValidator::promptIntInRange("Choose setting [0-6]: ", 0, 6);
        if (op == 0) {
            return;
        }

        try {
            if (op == 1) {
                const int p = InputValidator::promptIntInRange(
                    "Enter precision (0-15): ",
                    SettingsManager::kMinPrecision,
                    SettingsManager::kMaxPrecision);
                settings_.setPrecision(p);
                settings_.saveToFile();
                printSuccess("Decimal precision updated to " + std::to_string(p) + ".");
            } else if (op == 2) {
                const AngleMode next = (cfg.angleMode == AngleMode::Degrees)
                    ? AngleMode::Radians
                    : AngleMode::Degrees;
                settings_.setAngleMode(next);
                sciCalc_.setAngleMode(next);
                settings_.saveToFile();
                printSuccess("Angle mode set to " + sciCalc_.angleModeLabel() + ".");
            } else if (op == 3) {
                const bool nextColor = !cfg.colorEnabled;
                settings_.setColorEnabled(nextColor);
                settings_.saveToFile();
                printSuccess(std::string("Colored output ") + (nextColor ? "enabled." : "disabled."));
            } else if (op == 4) {
                std::cout << "  [1] Standard (defaultfloat)\n";
                std::cout << "  [2] Fixed decimal\n";
                std::cout << "  [3] Scientific notation\n";
                const int fChoice = InputValidator::promptIntInRange("Select format [1-3]: ", 1, 3);
                NumberFormatMode mode = NumberFormatMode::Standard;
                if (fChoice == 2) {
                    mode = NumberFormatMode::Fixed;
                } else if (fChoice == 3) {
                    mode = NumberFormatMode::Scientific;
                }
                settings_.setNumberFormat(mode);
                settings_.saveToFile();
                printSuccess("Number format set to " + SettingsManager::formatToString(mode) + ".");
            } else if (op == 5) {
                const std::string confirm = InputValidator::toLower(
                    InputValidator::trim(InputValidator::readLine("Clear all calculation history? (y/n): ")));
                if (confirm == "y" || confirm == "yes") {
                    history_.clearHistory();
                    printSuccess("Calculation history cleared.");
                } else {
                    printInfo("Cancelled.");
                }
            } else if (op == 6) {
                settings_.resetToDefaults();
                sciCalc_.setAngleMode(settings_.getSettings().angleMode);
                settings_.saveToFile();
                printSuccess("Settings restored to defaults.");
            }
        } catch (const std::exception& ex) {
            printError(ex.what());
        }

        pauseForEnter();
    }
}

void UserInterface::handleAboutScreen() const {
    std::cout << colorize("--- About Smart Calculator ---\n", kCyan);
    std::cout << "  Application : Smart Calculator v1.0.0\n";
    std::cout << "  Standard    : ISO C++17 (Standard Template Library)\n";
    std::cout << "  Build System: CMake + MinGW / MSYS2 GCC\n";
    std::cout << "  Storage     : Local text files (data/history.txt, data/settings.txt)\n";
    std::cout << "  Modules     : Basic, Scientific, Percentage, Power/Root, Base Converter,\n";
    std::cout << "                Persistent History, Persistent Settings, Input Validation\n";
    pauseForEnter();
}
