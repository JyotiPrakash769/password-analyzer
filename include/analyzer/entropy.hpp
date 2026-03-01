#pragma once
#include <string>

namespace analyzer {

struct EntropyResult {
    double bits;
    std::string strength;
    int charset_size;
};

class EntropyCalculator {
public:
    static EntropyResult calculate(const std::string& password);
};

} // namespace analyzer
