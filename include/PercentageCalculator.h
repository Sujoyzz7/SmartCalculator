#ifndef SMART_CALCULATOR_PERCENTAGE_CALCULATOR_H
#define SMART_CALCULATOR_PERCENTAGE_CALCULATOR_H

struct DiscountResult {
    double originalPrice = 0.0;
    double discountPercent = 0.0;
    double discountAmount = 0.0;
    double finalPrice = 0.0;
};

struct TaxResult {
    double baseAmount = 0.0;
    double taxPercent = 0.0;
    double taxAmount = 0.0;
    double totalAmount = 0.0;
};

class PercentageCalculator {
public:
    // Returns (percent / 100.0) * value
    double percentageOf(double percent, double value) const;

    // Percentage change from oldValue to newValue: ((newValue - oldValue) / |oldValue|) * 100
    double percentageIncrease(double oldValue, double newValue) const;
    double percentageDecrease(double oldValue, double newValue) const;

    // Symmetric percentage difference: (|a - b| / ((|a| + |b|) / 2)) * 100
    double percentageDifference(double a, double b) const;

    // Discount calculation
    DiscountResult calculateDiscount(double originalPrice, double discountPercent) const;

    // Tax / VAT calculation
    TaxResult calculateTax(double baseAmount, double taxPercent) const;
};

#endif // SMART_CALCULATOR_PERCENTAGE_CALCULATOR_H
