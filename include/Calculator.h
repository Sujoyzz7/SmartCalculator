#ifndef SMART_CALCULATOR_CALCULATOR_H
#define SMART_CALCULATOR_CALCULATOR_H

class Calculator {
public:
    // Basic arithmetic operations
    double add(double a, double b) const;
    double subtract(double a, double b) const;
    double multiply(double a, double b) const;
    double divide(double a, double b) const;
    double modulus(double a, double b) const;

    // Power and root operations
    double square(double x) const;
    double cube(double x) const;
    double power(double base, double exponent) const;
    double squareRoot(double x) const;
    double cubeRoot(double x) const;
    double nthRoot(double x, double n) const;
};

#endif // SMART_CALCULATOR_CALCULATOR_H
