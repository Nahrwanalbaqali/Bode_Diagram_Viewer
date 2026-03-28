#include "TransferFunction.h"
#include <cmath>
#include <limits>

// Define PI if not available
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

TransferFunction::TransferFunction(const std::vector<double>& numCoeffs, const std::vector<double>& denCoeffs)
    : numerator(numCoeffs), denominator(denCoeffs) {}

std::complex<double> TransferFunction::evaluatePolynomial(const std::vector<double>& coeffs, std::complex<double> s) const {
    std::complex<double> result(0.0, 0.0);
    int degree = coeffs.size() - 1;
    
    // Horner's method or standard polynomial evaluation
    for (size_t i = 0; i < coeffs.size(); ++i) {
        result += coeffs[i] * std::pow(s, degree - i);
    }
    return result;
}

std::complex<double> TransferFunction::evaluateAt(double omega) const {
    std::complex<double> s(0.0, omega); // s = j*omega
    std::complex<double> num_val = evaluatePolynomial(numerator, s);
    std::complex<double> den_val = evaluatePolynomial(denominator, s);
    
    if (std::abs(den_val) == 0.0) {
        return std::complex<double>(std::numeric_limits<double>::infinity(), 0.0);
    }
    return num_val / den_val;
}

std::vector<BodePoint> TransferFunction::computeBodeData(double w_min, double w_max, int num_points) const {
    std::vector<BodePoint> data;
    if (num_points <= 1 || w_min <= 0 || w_max <= w_min) return data;

    // Logarithmic spacing for frequency
    double log_min = std::log10(w_min);
    double log_max = std::log10(w_max);
    double step = (log_max - log_min) / (num_points - 1);

    for (int i = 0; i < num_points; ++i) {
        double omega = std::pow(10, log_min + i * step);
        std::complex<double> h_val = evaluateAt(omega);
        
        BodePoint pt;
        pt.frequency = omega;
        pt.magnitude_dB = 20.0 * std::log10(std::abs(h_val));
        pt.phase_deg = std::arg(h_val) * (180.0 / M_PI); // Convert radians to degrees
        
        data.push_back(pt);
    }
    return data;
}

StabilityMargins TransferFunction::computeMargins(const std::vector<BodePoint>& bodeData) const {
    StabilityMargins margins;
    margins.gainMargin_dB = std::numeric_limits<double>::quiet_NaN();
    margins.phaseMargin_deg = std::numeric_limits<double>::quiet_NaN();
    margins.gainCrossoverFreq = std::numeric_limits<double>::quiet_NaN();
    margins.phaseCrossoverFreq = std::numeric_limits<double>::quiet_NaN();

    // Basic linear search to find crossovers (0 dB and -180 deg)
    for (size_t i = 1; i < bodeData.size(); ++i) {
        // Gain Crossover: Magnitude crosses 0 dB
        if ((bodeData[i-1].magnitude_dB > 0 && bodeData[i].magnitude_dB <= 0) ||
            (bodeData[i-1].magnitude_dB < 0 && bodeData[i].magnitude_dB >= 0)) {
            margins.gainCrossoverFreq = bodeData[i].frequency;
            // Phase Margin = 180 + Phase at Gain Crossover
            margins.phaseMargin_deg = 180.0 + bodeData[i].phase_deg; 
        }

        // Phase Crossover: Phase crosses -180 degrees
        if ((bodeData[i-1].phase_deg > -180.0 && bodeData[i].phase_deg <= -180.0) ||
            (bodeData[i-1].phase_deg < -180.0 && bodeData[i].phase_deg >= -180.0)) {
            margins.phaseCrossoverFreq = bodeData[i].frequency;
            // Gain Margin = 0 - Magnitude at Phase Crossover
            margins.gainMargin_dB = -bodeData[i].magnitude_dB;
        }
    }
    return margins;
}