// io_and_parsing.cpp — Fast I/O setup, whitespace-trimming split(), and
// line-by-line integer/token parsing for messy multi-delimiter inputs.
// Time: O(N) per parse  Space: O(N) for token storage

#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// Call once at the start of main() for maximum I/O speed.
inline void fastIO() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
}

// Trim leading and trailing whitespace using std::isspace safely.
inline std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    if (start == s.size()) return "";
    size_t end = s.size() - 1;
    while (end > start && std::isspace(static_cast<unsigned char>(s[end]))) {
        --end;
    }
    return s.substr(start, end - start + 1);
}

// Split `s` by a single character delimiter; trims each token and skips empties.
std::vector<std::string> split(const std::string& s, char delim) {
    std::vector<std::string> tokens;
    std::istringstream stream(s);
    std::string token;
    while (std::getline(stream, token, delim)) {
        std::string t = trim(token);
        if (!t.empty()) tokens.push_back(t);
    }
    return tokens;
}

// Parse all valid 64-bit integers from a string with mixed delimiters.
// Safely ignores standalone '-', '-abc', and out-of-range numeric tokens.
std::vector<long long> parseInts(const std::string& line) {
    std::vector<long long> nums;
    std::string cur;
    auto flush = [&]() {
        if (!cur.empty() && cur != "-") {
            try {
                nums.push_back(std::stoll(cur));
            } catch (const std::out_of_range&) {
                // Ignore tokens exceeding signed 64-bit range.
            }
        }
        cur.clear();
    };

    for (char ch : line) {
        unsigned char uc = static_cast<unsigned char>(ch);
        if (std::isdigit(uc)) {
            cur += ch;
        } else if (ch == '-') {
            if (!cur.empty()) flush();
            cur = "-";
        } else {
            flush();
        }
    }
    flush();
    return nums;
}

// Read all whitespace-separated tokens from stdin.
std::vector<std::string> readAllTokens() {
    std::vector<std::string> tokens;
    std::string t;
    while (std::cin >> t) tokens.push_back(t);
    return tokens;
}

// Read all lines from stdin; trims each line.
std::vector<std::string> readAllLines() {
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(std::cin, line)) {
        lines.push_back(trim(line));
    }
    return lines;
}
