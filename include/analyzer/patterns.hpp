#pragma once
#include <string>
#include <vector>

namespace analyzer {
struct PatternMatch {
    std::string type;
    std::string value;
    int risk_score;
};

class PatternDetector {
public:
    static std::vector<PatternMatch> detect(const std::string& password);
};
}
