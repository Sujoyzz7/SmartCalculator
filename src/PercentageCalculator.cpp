#include "PercentageCalculator.h"
#include "InputValidator.h"

#include <cmath>
#include <stdexcept>

double PercentageCalculator::percentageOf(double percent, double value) const {
    InputValidator::ensureFinite(percent, "Percentage");
    InputValidator::ensureFinite(value, "Value");
    const double result = (percent / 100.0) * value;
    InputValidator::ensureFinite(result, "Percentage calculation");
    return result;
}

double PercentageCalculator::percentageIncrease(double oldValue, double newValue) const {
    InputValidator::ensureFinite(oldValue, "Original value");
    InputValidator::ensureFinite(newValue, "New value");
    if (oldValue == 0.0) {
        throw std::domain_error("Percentage increase is undefined when original value is zero.");
    }
    const double result = ((newValue - oldValue) / std::fabs(oldValue)) * 100.0;
    InputValidator::ensureFinite(result, "Percentage increase");
    return result;
}

double PercentageCalculator::percentageDecrease(double oldValue, double newValue) const {
    InputValidator::ensureFinite(oldValue, "Original value");
    InputValidator::ensureFinite(newValue, "New value");
    if (oldValue == 0.0) {
        throw std::domain_error("Percentage decrease is undefined when original value is zero.");
    }
    const double result = ((oldValue - newValue) / std::fabs(oldValue)) * 100.0;
    InputValidator::ensureFinite(result, "Percentage decrease");
    return result;
}

double PercentageCalculator::percentageDifference(double a, double b) const {
    InputValidator::ensureFinite(a, "First value");
    InputValidator::ensureFinite(b, "Second value");
    const double avgAbs = (std::fabs(a) + std::fabs(b)) / 2.0;
    if (avgAbs == 0.0) {
        throw std::domain_error("Percentage difference is undefined when both values are zero.");
    }
    const double result = (std::fabs(a - b) / avgAbs) * 100.0;
    InputValidator::ensureFinite(result, "Percentage difference");
    return result;
}

DiscountResult PercentageCalculator::calculateDiscount(double originalPrice, double discountPercent) const {
    InputValidator::ensureFinite(originalPrice, "Original price");
    InputValidator::ensureFinite(discountPercent, "Discount percentage");
    if (originalPrice < 0.0) {
        throw std::domain_error("Original price cannot be negative.");
    }
    if (discountPercent < 0.0 || discountPercent > 100.0) {
        throw std::domain_error("Discount percentage must be between 0 and 100.");
    }

    DiscountResult out;
    out.originalPrice = originalPrice;
    out.discountPercent = discountPercent;
    out.discountAmount = (discountPercent / 100.0) * originalPrice;
    out.finalPrice = originalPrice - out.discountAmount;
    InputValidator::ensureFinite(out.discountAmount, "Discount amount");
    InputValidator::ensureFinite(out.finalPrice, "Final price");
    return out;
}

TaxResult PercentageCalculator::calculateTax(double baseAmount, double taxPercent) const {
    InputValidator::ensureFinite(baseAmount, "Base amount");
    InputValidator::ensureFinite(taxPercent, "Tax percentage");
    if (baseAmount < 0.0) {
        throw std::domain_error("Base amount cannot be negative.");
    }
    if (taxPercent < 0.0) {
        throw std::domain_error("Tax percentage cannot be negative.");
    }

    TaxResult out;
    out.baseAmount = baseAmount;
    out.taxPercent = taxPercent;
    out.taxAmount = (taxPercent / 100.0) * baseAmount;
    out.totalAmount = baseAmount + out.taxAmount;
    InputValidator::ensureFinite(out.taxAmount, "Tax amount");
    InputValidator::ensureFinite(out.totalAmount, "Total amount");
    return out;
}
