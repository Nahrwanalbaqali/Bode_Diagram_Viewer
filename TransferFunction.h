#ifndef TRANSFERFUNCTION_H
#define TRANSFERFUNCTION_H

#include <vector>
#include <complex>

// Structure to hold a single point on the Bode plot
struct BodePoint {
    double frequency;    // Frequency (omega) in rad/s
    double magnitude_dB; // Magnitude in Decibels
    double phase_deg;    // Phase in Degrees
};

// Structure to hold the stability margins
struct StabilityMargins {
    double gainMargin_dB;
    double phaseMargin_deg;
    double gainCrossoverFreq;  // Frequency where Magnitude crosses 0 dB
    double phaseCrossoverFreq; // Frequency where Phase crosses -180 degrees
};

class TransferFunction {
public:
    // Constructor takes coefficients of the numerator and denominator polynomials
    // e.g., s^2 + 2s + 1 would be {1.0, 2.0, 1.0}
    TransferFunction(const std::vector<double>& numCoeffs, const std::vector<double>& denCoeffs);

    // Computes the Bode plot data over a logarithmic frequency range
    std::vector<BodePoint> computeBodeData(double w_min, double w_max, int num_points) const;

    // Approximates the stability margins based on the computed data
    StabilityMargins computeMargins(const std::vector<BodePoint>& bodeData) const;

private:
    std::vector<double> numerator;
    std::vector<double> denominator;

    // Evaluates the polynomial at a specific complex value 's'
    std::complex<double> evaluatePolynomial(const std::vector<double>& coeffs, std::complex<double> s) const;

    // Evaluates the full transfer function H(s) at s = j*omega
    std::complex<double> evaluateAt(double omega) const;
};

#endif // TRANSFERFUNCTION_H