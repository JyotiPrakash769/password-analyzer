#include "analyzer/cracktime.hpp"
#include <cmath>
#include <string>

namespace analyzer {

std::string CrackTimeEstimator::estimate(double entropy_bits, double& out_seconds) {
    // 10^10 guesses per second (GPU cluster assumption)
    double guesses_per_second = 1e10;
    
    // Total possible combinations = 2^entropy_bits
    // Average guesses to crack = Combinations / 2
    double combinations = std::pow(2.0, entropy_bits);
    double seconds = (combinations / 2.0) / guesses_per_second;
    
    out_seconds = seconds;
    
    if (seconds < 1.0) return "Instant";
    if (seconds < 60.0) return std::to_string(static_cast<long long>(seconds)) + " seconds";
    
    double minutes = seconds / 60.0;
    if (minutes < 60.0) return std::to_string(static_cast<long long>(minutes)) + " minutes";
    
    double hours = minutes / 60.0;
    if (hours < 24.0) return std::to_string(static_cast<long long>(hours)) + " hours";
    
    double days = hours / 24.0;
    if (days < 365.0) return std::to_string(static_cast<long long>(days)) + " days";
    
    double years = days / 365.0;
    if (years < 1e3) return std::to_string(static_cast<long long>(years)) + " years";
    if (years < 1e6) return std::to_string(static_cast<long long>(years / 1e3)) + " thousand years";
    if (years < 1e9) return std::to_string(static_cast<long long>(years / 1e6)) + " million years";
    
    return std::to_string(static_cast<long long>(years / 1e9)) + " billion years";
}

} // namespace analyzer
