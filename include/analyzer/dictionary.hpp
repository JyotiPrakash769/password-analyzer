#pragma once
#include <string>
#include <unordered_set>

namespace analyzer {
class DictionaryMatcher {
public:
    static bool load(const std::string& filepath);
    static bool is_common(const std::string& password);
    static bool has_common_substring(const std::string& password, int min_length = 5);
private:
    static std::unordered_set<std::string> dictionary;
};
}
