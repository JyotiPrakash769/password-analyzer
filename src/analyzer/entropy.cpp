#include "analyzer/entropy.hpp"
#include <cmath>
#include <cctype>

namespace analyzer {

EntropyResult EntropyCalculator::calculate(const std::string& password) {
    if (password.empty()) {
        return {0.0, "Very Weak", 0};
    }
    
    bool has_lower = false;
    bool has_upper = false;
    bool has_digit = false;
    bool has_symbol = false;
    
    for (char c : password) {
        if (std::islower(c)) has_lower = true;
        else if (std::isupper(c)) has_upper = true;
        else if (std::isdigit(c)) has_digit = true;
        else has_symbol = true;
    }
    
    int pool_size = 0;
    if (has_lower) pool_size += 26;
    if (has_upper) pool_size += 26;
    if (has_digit) pool_size += 10;
    if (has_symbol) pool_size += 32; // Approx symbols
    
    // Entropy = length * log2(pool_size)
    double entropy = password.length() * (pool_size > 0 ? std::log2(pool_size) : 0);
    
    std::string strength;
    if (entropy < 28) strength = "Very Weak";
    else if (entropy < 36) strength = "Weak";
    else if (entropy < 60) strength = "Fair";
    else if (entropy < 128) strength = "Strong";
    else strength = "Very Strong";
    
    return {entropy, strength, pool_size};
}

} // namespace analyzer
