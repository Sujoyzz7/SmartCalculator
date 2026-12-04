#include "Calculator.h"
#include "HistoryManager.h"
#include "InputValidator.h"
#include "NumberConverter.h"
#include "PercentageCalculator.h"
#include "ScientificCalculator.h"
#include "SettingsManager.h"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <stdexcept>

namespace {

bool approxEqual(double a, double b, double tol = 1e-6) {
    return std::fabs(a - b) <= tol;
}

template <typename Fn>
bool throwsException(Fn&& fn) {
    try {
        fn();
        return false;
    } catch (const std::exception&) {
        return true;
    }
}

void testBasicCalculator() {
    Calculator calc;
    assert(approxEqual(calc.add(10.0, 20.0), 30.0));
    assert(approxEqual(calc.subtract(50.0, 15.0), 35.0));
    assert(approxEqual(calc.multiply(12.0, 5.0), 60.0));
    assert(approxEqual(calc.divide(100.0, 4.0), 25.0));
    assert(approxEqual(calc.modulus(17.0, 5.0), 2.0));

    assert(throwsException([&]() { (void)calc.divide(10.0, 0.0); }));
    assert(throwsException([&]() { (void)calc.modulus(10.0, 0.0); }));
}

void testScientificCalculator() {
    ScientificCalculator sci(AngleMode::Degrees);
    assert(approxEqual(sci.sine(30.0), 0.5));
    assert(approxEqual(sci.cosine(60.0), 0.5));
    assert(approxEqual(sci.tangent(45.0), 1.0));
    assert(approxEqual(sci.logBase10(100.0), 2.0));
    assert(approxEqual(sci.naturalLog(std::exp(1.0)), 1.0));
    assert(sci.factorial(5) == 120ULL);
    assert(sci.factorial(0) == 1ULL);

    sci.setAngleMode(AngleMode::Radians);
    assert(approxEqual(sci.sine(ScientificCalculator::kPi / 6.0), 0.5));

    assert(throwsException([&]() { (void)sci.logBase10(0.0); }));
    assert(throwsException([&]() { (void)sci.naturalLog(-2.0); }));
    assert(throwsException([&]() { (void)sci.arcSine(1.5); }));
    assert(throwsException([&]() { (void)sci.factorial(-1); }));
    assert(throwsException([&]() { (void)sci.factorial(21); }));
}

void testPercentageAndPowerRoots() {
    PercentageCalculator pct;
    Calculator calc;

    assert(approxEqual(pct.percentageOf(20.0, 1000.0), 200.0));
    const DiscountResult disc = pct.calculateDiscount(1000.0, 20.0);
    assert(approxEqual(disc.discountAmount, 200.0));
    assert(approxEqual(disc.finalPrice, 800.0));

    const TaxResult tax = pct.calculateTax(500.0, 15.0);
    assert(approxEqual(tax.taxAmount, 75.0));
    assert(approxEqual(tax.totalAmount, 575.0));

    assert(approxEqual(calc.square(9.0), 81.0));
    assert(approxEqual(calc.cube(4.0), 64.0));
    assert(approxEqual(calc.power(2.0, 5.0), 32.0));
    assert(approxEqual(calc.squareRoot(144.0), 12.0));
    assert(approxEqual(calc.cubeRoot(27.0), 3.0));
    assert(approxEqual(calc.nthRoot(16.0, 4.0), 2.0));

    assert(throwsException([&]() { (void)calc.squareRoot(-1.0); }));
    assert(throwsException([&]() { (void)pct.calculateDiscount(100.0, 120.0); }));
}

void testNumberConverter() {
    NumberConverter conv;
    assert(conv.decimalToBinary(10) == "1010");
    assert(conv.decimalToOctal(10) == "12");
    assert(conv.decimalToHexadecimal(255, true) == "FF");

    assert(conv.binaryToDecimal("1010") == 10);
    assert(conv.octalToDecimal("12") == 10);
    assert(conv.hexadecimalToDecimal("FF") == 255);
    assert(conv.convertBase("1010", 2, 16, true) == "A");

    assert(throwsException([&]() { (void)conv.binaryToDecimal("102"); }));
    assert(throwsException([&]() { (void)conv.octalToDecimal("89"); }));
    assert(throwsException([&]() { (void)conv.hexadecimalToDecimal("ZZ"); }));
}

void testPersistenceAndValidation() {
    assert(throwsException([&]() { (void)InputValidator::parseDouble("", "Value"); }));
    assert(throwsException([&]() { (void)InputValidator::parseDouble("abc", "Value"); }));

    const std::string histFile = "test_history_temp.txt";
    const std::string setFile = "test_settings_temp.txt";

    {
        HistoryManager hm(histFile);
        hm.clearHistory();
        hm.addEntryWithTimestamp("2026-12-04 12:30", "25 + 50", "75");
        hm.addEntryWithTimestamp("2026-12-04 12:31", "100 / 4", "25");

        HistoryManager loaded(histFile);
        assert(loaded.loadFromFile());
        assert(loaded.getEntries().size() == 2);
        assert(loaded.search("100 / 4").size() == 1);
    }

    {
        SettingsManager sm(setFile);
        sm.setPrecision(4);
        sm.setAngleMode(AngleMode::Radians);
        sm.setColorEnabled(false);
        sm.setNumberFormat(NumberFormatMode::Fixed);
        assert(sm.saveToFile());

        SettingsManager loaded(setFile);
        assert(loaded.loadFromFile());
        assert(loaded.getSettings().precision == 4);
        assert(loaded.getSettings().angleMode == AngleMode::Radians);
        assert(!loaded.getSettings().colorEnabled);
        assert(loaded.getSettings().numberFormat == NumberFormatMode::Fixed);
    }

    std::remove(histFile.c_str());
    std::remove(setFile.c_str());
}

} // namespace

int main() {
    testBasicCalculator();
    testScientificCalculator();
    testPercentageAndPowerRoots();
    testNumberConverter();
    testPersistenceAndValidation();

    std::cout << "[PASS] All SmartCalculator unit tests passed.\n";
    return 0;
}
