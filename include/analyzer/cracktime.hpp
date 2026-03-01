#pragma once
#include <string>

namespace analyzer {

class CrackTimeEstimator {
public:
    // Takes entropy bits and returns a human-readable crack time and raw seconds
    static std::string estimate(double entropy_bits, double& out_seconds);
};

} // namespace analyzer
