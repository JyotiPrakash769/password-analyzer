#include "analyzer/generator.hpp"
#include <random>

namespace analyzer {
std::string PasswordGenerator::generate(const Options& options) {
    std::string lower_chars = "abcdefghijklmnopqrstuvwxyz";
    std::string upper_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::string digit_chars = "0123456789";
    std::string symbol_chars = "!@#$%^&*()-_=+[]{}|;:,.<>?";
    
    std::string pool;
    if (options.use_lower) pool += lower_chars;
    if (options.use_upper) pool += upper_chars;
    if (options.use_digits) pool += digit_chars;
    if (options.use_symbols) pool += symbol_chars;
    
    if (pool.empty()) return "";
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, pool.length() - 1);
    
    std::string result;
    for (int i = 0; i < options.length; ++i) {
        result += pool[dist(gen)];
    }
    return result;
}
}
