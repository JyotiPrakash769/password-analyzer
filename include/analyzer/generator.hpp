#pragma once
#include <string>

namespace analyzer {
class PasswordGenerator {
public:
    struct Options {
        int length = 16;
        bool use_upper = true;
        bool use_lower = true;
        bool use_digits = true;
        bool use_symbols = true;
    };
    static std::string generate(const Options& options);
};
}
