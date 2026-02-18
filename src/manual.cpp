#include "manual.hpp"

vector<string> Parse::split(const string& input, const char& delimiter) {
    vector<string> tokens;
    string token;
    istringstream stream(input);
    while (getline(stream, token, delimiter)) {
        tokens.push_back(token);
    }

    return tokens;
} 
