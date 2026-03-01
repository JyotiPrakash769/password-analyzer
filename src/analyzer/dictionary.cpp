#include "analyzer/dictionary.hpp"
#include <fstream>
#include <algorithm>
#include <cctype>

namespace analyzer {

std::unordered_set<std::string> DictionaryMatcher::dictionary;

bool DictionaryMatcher::load(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) return false;
    
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            dictionary.insert(line);
        }
    }
    return true;
}

bool DictionaryMatcher::is_common(const std::string& password) {
    if (dictionary.empty()) return false;
    return dictionary.find(password) != dictionary.end();
}

bool DictionaryMatcher::has_common_substring(const std::string& password, int min_length) {
    if (dictionary.empty()) return false;
    if (password.length() < static_cast<size_t>(min_length)) return false;
    
    std::string lower_pw = password;
    std::transform(lower_pw.begin(), lower_pw.end(), lower_pw.begin(),
        [](unsigned char c){ return std::tolower(c); });
        
    for (const auto& word : dictionary) {
        if (word.length() >= static_cast<size_t>(min_length)) {
            if (lower_pw.find(word) != std::string::npos) {
                return true;
            }
        }
    }
    return false;
}

}
