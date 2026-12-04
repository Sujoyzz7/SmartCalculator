#include "Calculator.h"
#include "InputValidator.h"

#include <cmath>
#include <stdexcept>

double Calculator::add(double a, double b) const {
    InputValidator::ensureFinite(a, "First operand");
    InputValidator::ensureFinite(b, "Second operand");
    const double result = a + b;
    InputValidator::ensureFinite(result, "Addition");
    return result;
}

double Calculator::subtract(double a, double b) const {
    InputValidator::ensureFinite(a, "First operand");
    InputValidator::ensureFinite(b, "Second operand");
    const double result = a - b;
    InputValidator::ensureFinite(result, "Subtraction");
    return result;
}

double Calculator::multiply(double a, double b) const {
    InputValidator::ensureFinite(a, "First operand");
    InputValidator::ensureFinite(b, "Second operand");
    const double result = a * b;
    InputValidator::ensureFinite(result, "Multiplication");
    return result;
}

double Calculator::divide(double a, double b) const {
    InputValidator::ensureFinite(a, "Dividend");
    InputValidator::ensureFinite(b, "Divisor");
    if (b == 0.0) {
        throw std::domain_error("Division by zero is not allowed.");
    }
    const double result = a / b;
    InputValidator::ensureFinite(result, "Division");
    return result;
}

double Calculator::modulus(double a, double b) const {
    InputValidator::ensureFinite(a, "Dividend");
    InputValidator::ensureFinite(b, "Divisor");
    if (b == 0.0) {
        throw std::domain_error("Modulus by zero is not allowed.");
    }
    const double result = std::fmod(a, b);
    InputValidator::ensureFinite(result, "Modulus");
    return result;
}

double Calculator::square(double x) const {
    return power(x, 2.0);
}

double Calculator::cube(double x) const {
    return power(x, 3.0);
}

double Calculator::power(double base, double exponent) const {
    InputValidator::ensureFinite(base, "Base");
    InputValidator::ensureFinite(exponent, "Exponent");

    if (base == 0.0 && exponent < 0.0) {
        throw std::domain_error("Zero cannot be raised to a negative power.");
    }
    if (base < 0.0 && std::floor(exponent) != exponent) {
        throw std::domain_error("Negative base with a non-integer exponent is not a real number.");
    }

    const double result = std::pow(base, exponent);
    InputValidator::ensureFinite(result, "Power operation");
    return result;
}

double Calculator::squareRoot(double x) const {
    InputValidator::ensureFinite(x, "Input value");
    if (x < 0.0) {
        throw std::domain_error("Square root of a negative number is not defined in real numbers.");
    }
    const double result = std::sqrt(x);
    InputValidator::ensureFinite(result, "Square root");
    return result;
}

double Calculator::cubeRoot(double x) const {
    InputValidator::ensureFinite(x, "Input value");
    const double result = std::cbrt(x);
    InputValidator::ensureFinite(result, "Cube root");
    return result;
}

double Calculator::nthRoot(double x, double n) const {
    InputValidator::ensureFinite(x, "Radicand");
    InputValidator::ensureFinite(n, "Root degree");

    if (n == 0.0) {
        throw std::domain_error("Root degree cannot be zero.");
    }
    if (x < 0.0) {
        const double roundedN = std::round(n);
        const bool isOddInteger = (std::fabs(n - roundedN) < 1e-12) &&
                                (static_cast<long long>(roundedN) % 2 != 0);
        if (!isOddInteger) {
            throw std::domain_error("Even or non-integer root of a negative number is not real.");
        }
        const double result = -std::pow(std::fabs(x), 1.0 / roundedN);
        InputValidator::ensureFinite(result, "Nth root");
        return result;
    }

    const double result = std::pow(x, 1.0 / n);
    InputValidator::ensureFinite(result, "Nth root");
    return result;
}
