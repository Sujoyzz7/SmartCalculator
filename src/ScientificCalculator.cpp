#include "ScientificCalculator.h"
#include "InputValidator.h"

#include <cmath>
#include <stdexcept>

ScientificCalculator::ScientificCalculator(AngleMode mode) : angleMode_(mode) {}

void ScientificCalculator::setAngleMode(AngleMode mode) {
    angleMode_ = mode;
}

AngleMode ScientificCalculator::getAngleMode() const {
    return angleMode_;
}

std::string ScientificCalculator::angleModeLabel() const {
    return (angleMode_ == AngleMode::Degrees) ? "DEG" : "RAD";
}

double ScientificCalculator::toRadians(double angle) const {
    InputValidator::ensureFinite(angle, "Angle");
    if (angleMode_ == AngleMode::Degrees) {
        return angle * (kPi / 180.0);
    }
    return angle;
}

double ScientificCalculator::fromRadians(double radians) const {
    InputValidator::ensureFinite(radians, "Angle in radians");
    if (angleMode_ == AngleMode::Degrees) {
        return radians * (180.0 / kPi);
    }
    return radians;
}

double ScientificCalculator::sine(double angle) const {
    const double rad = toRadians(angle);
    if (angleMode_ == AngleMode::Degrees && std::fmod(angle, 180.0) == 0.0) {
        return 0.0;
    }
    const double result = std::sin(rad);
    InputValidator::ensureFinite(result, "Sine");
    return result;
}

double ScientificCalculator::cosine(double angle) const {
    const double rad = toRadians(angle);
    if (angleMode_ == AngleMode::Degrees) {
        const double mod180 = std::fmod(std::fabs(angle), 180.0);
        if (mod180 == 90.0) {
            return 0.0;
        }
    }
    const double result = std::cos(rad);
    InputValidator::ensureFinite(result, "Cosine");
    return result;
}

double ScientificCalculator::tangent(double angle) const {
    if (angleMode_ == AngleMode::Degrees) {
        const double mod180 = std::fmod(std::fabs(angle), 180.0);
        if (mod180 == 90.0) {
            throw std::domain_error("Tangent is undefined at 90 degrees (and odd multiples).");
        }
        if (std::fmod(angle, 180.0) == 0.0) {
            return 0.0;
        }
    } else {
        const double cosVal = std::cos(angle);
        if (std::fabs(cosVal) < 1e-15) {
            throw std::domain_error("Tangent is undefined at odd multiples of pi/2 radians.");
        }
    }

    const double result = std::tan(toRadians(angle));
    InputValidator::ensureFinite(result, "Tangent");
    return result;
}

double ScientificCalculator::arcSine(double value) const {
    InputValidator::ensureFinite(value, "Input");
    if (value < -1.0 || value > 1.0) {
        throw std::domain_error("Arc sine domain is [-1, 1].");
    }
    const double result = fromRadians(std::asin(value));
    InputValidator::ensureFinite(result, "Arc sine");
    return result;
}

double ScientificCalculator::arcCosine(double value) const {
    InputValidator::ensureFinite(value, "Input");
    if (value < -1.0 || value > 1.0) {
        throw std::domain_error("Arc cosine domain is [-1, 1].");
    }
    const double result = fromRadians(std::acos(value));
    InputValidator::ensureFinite(result, "Arc cosine");
    return result;
}

double ScientificCalculator::arcTangent(double value) const {
    InputValidator::ensureFinite(value, "Input");
    const double result = fromRadians(std::atan(value));
    InputValidator::ensureFinite(result, "Arc tangent");
    return result;
}

double ScientificCalculator::logBase10(double x) const {
    InputValidator::ensureFinite(x, "Input");
    if (x <= 0.0) {
        throw std::domain_error("Base-10 logarithm requires a positive number (> 0).");
    }
    const double result = std::log10(x);
    InputValidator::ensureFinite(result, "Base-10 logarithm");
    return result;
}

double ScientificCalculator::naturalLog(double x) const {
    InputValidator::ensureFinite(x, "Input");
    if (x <= 0.0) {
        throw std::domain_error("Natural logarithm requires a positive number (> 0).");
    }
    const double result = std::log(x);
    InputValidator::ensureFinite(result, "Natural logarithm");
    return result;
}

double ScientificCalculator::exponential(double x) const {
    InputValidator::ensureFinite(x, "Exponent");
    const double result = std::exp(x);
    InputValidator::ensureFinite(result, "Exponential");
    return result;
}

unsigned long long ScientificCalculator::factorial(int n) const {
    if (n < 0) {
        throw std::domain_error("Factorial only supports non-negative integers (>= 0).");
    }
    if (n > 20) {
        throw std::overflow_error("Factorial supports integers up to 20 to prevent 64-bit overflow.");
    }

    unsigned long long acc = 1ULL;
    for (int i = 2; i <= n; ++i) {
        acc *= static_cast<unsigned long long>(i);
    }
    return acc;
}

double ScientificCalculator::absoluteValue(double x) const {
    InputValidator::ensureFinite(x, "Input");
    return std::fabs(x);
}

double ScientificCalculator::roundValue(double x) const {
    InputValidator::ensureFinite(x, "Input");
    return std::round(x);
}

double ScientificCalculator::ceilValue(double x) const {
    InputValidator::ensureFinite(x, "Input");
    return std::ceil(x);
}

double ScientificCalculator::floorValue(double x) const {
    InputValidator::ensureFinite(x, "Input");
    return std::floor(x);
}
