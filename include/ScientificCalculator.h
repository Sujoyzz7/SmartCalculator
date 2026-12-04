#ifndef SMART_CALCULATOR_SCIENTIFIC_CALCULATOR_H
#define SMART_CALCULATOR_SCIENTIFIC_CALCULATOR_H

#include <string>

enum class AngleMode {
    Degrees,
    Radians
};

class ScientificCalculator {
public:
    static constexpr double kPi = 3.14159265358979323846;

    explicit ScientificCalculator(AngleMode mode = AngleMode::Degrees);

    void setAngleMode(AngleMode mode);
    AngleMode getAngleMode() const;
    std::string angleModeLabel() const;

    double toRadians(double angle) const;
    double fromRadians(double radians) const;

    // Trigonometric functions (respecting current angle mode)
    double sine(double angle) const;
    double cosine(double angle) const;
    double tangent(double angle) const;

    // Inverse trigonometric functions (returning angle in current mode)
    double arcSine(double value) const;
    double arcCosine(double value) const;
    double arcTangent(double value) const;

    // Logarithmic and exponential functions
    double logBase10(double x) const;
    double naturalLog(double x) const;
    double exponential(double x) const;

    // Combinatorial and rounding functions
    unsigned long long factorial(int n) const;
    double absoluteValue(double x) const;
    double roundValue(double x) const;
    double ceilValue(double x) const;
    double floorValue(double x) const;

private:
    AngleMode angleMode_;
};

#endif // SMART_CALCULATOR_SCIENTIFIC_CALCULATOR_H
