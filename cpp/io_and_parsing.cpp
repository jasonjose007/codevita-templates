// io_and_parsing.cpp — Fast I/O setup, whitespace-trimming split(), and
// line-by-line integer/token parsing for messy multi-delimiter inputs.
// Time: O(N) per parse  Space: O(N) for token storage

#include <string>
#include <sstream>
#include <vector>
#include <iostream>
#include <algorithm>

// Call once at the start of main() for maximum I/O speed.
inline void fastIO() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
}

// Trim leading and trailing whitespace (space, tab, \r, \n).
inline std::string trim(const std::string& s) {
    const std::string ws = " \t\r\n";
    size_t start = s.find_first_not_of(ws);
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(ws);
    return s.substr(start, end - start + 1);
}

// Split `s` by a single character delimiter; trims each token.
// Returns a vector of non-empty trimmed tokens.
// Example: split("1, 2,  3", ',') -> {"1","2","3"}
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

// Parse all integers from a string regardless of mixed delimiters.
// Works on lines like "3 5; 7,  2\t8" -> {3,5,7,2,8}
std::vector<long long> parseInts(const std::string& line) {
    std::vector<long long> nums;
    std::string cur;
    for (char c : line) {
        if (std::isdigit(c) || (c == '-' && cur.empty())) {
            cur += c;
        } else {
            if (!cur.empty()) {
                nums.push_back(std::stoll(cur));
                cur.clear();
            }
        }
    }
    if (!cur.empty()) nums.push_back(std::stoll(cur));
    return nums;
}

// Read all tokens from stdin as strings (space/newline separated).
// Use when input is well-structured but you want buffered token access.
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
        std::string t = trim(line);
        lines.push_back(t);
    }
    return lines;
}
