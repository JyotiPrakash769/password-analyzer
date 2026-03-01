#include "analyzer/patterns.hpp"
#include <regex>

namespace analyzer {
std::vector<PatternMatch> PatternDetector::detect(const std::string& password) {
    std::vector<PatternMatch> matches;
    
    std::regex year_regex("(19[0-9]{2}|20[0-2][0-9])");
    std::smatch year_match;
    if (std::regex_search(password, year_match, year_regex)) {
        matches.push_back({"Year", year_match.str(), 30});
    }
    
    std::regex email_regex("[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}");
    std::smatch email_match;
    if (std::regex_search(password, email_match, email_regex)) {
        matches.push_back({"Email", "Found email structure", 50});
    }
    
    bool is_sequential = false;
    int seq_count = 0;
    for (size_t i = 1; i < password.length(); ++i) {
        if (password[i] == password[i-1] + 1) seq_count++;
        else seq_count = 0;
        if (seq_count >= 3) { is_sequential = true; break; }
    }
    if (is_sequential) matches.push_back({"Sequential", "Sequential chars", 40});
    
    bool is_repeated = false;
    int rep_count = 0;
    for (size_t i = 1; i < password.length(); ++i) {
        if (password[i] == password[i-1]) rep_count++;
        else rep_count = 0;
        if (rep_count >= 2) { is_repeated = true; break; }
    }
    if (is_repeated) matches.push_back({"Repeated", "Repeated chars", 20});
    
    // Keyboard pattern (qwerty)
    if (password.find("qwerty") != std::string::npos || password.find("QWERTY") != std::string::npos) {
        matches.push_back({"Keyboard", "qwerty found", 40});
    }

    return matches;
}
}
