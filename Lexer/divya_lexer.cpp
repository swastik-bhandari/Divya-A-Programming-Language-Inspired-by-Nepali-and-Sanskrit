#include "divya_lexer.h"

// Initialize the keywords set
std::unordered_set<std::string> keywords = {
    "sankhya", "vhana", "bandhan", "karya", "karma",
    "mukhya", "rup", "maan", "sthira", "yadi",
    "anya", "pratyek", "jab", "feraa", "samavesh",
    "ksetra", "ank", "satya", "mithya"
};

// Check if character is a symbol
bool isSymbol(char c) {
    std::string symbols = "=+/*()-{};,"; 
    return symbols.find(c) != std::string::npos;
}

// Trim whitespace from start and end (optional, for debug)
std::string trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

// Simple lexer: returns vector of token pairs (value, type)
std::vector<std::pair<std::string, std::string>> tokenize(const std::string& code) {
    std::vector<std::pair<std::string, std::string>> tokens;
    size_t i = 0;
    size_t n = code.size();

    while (i < n) {
        char c = code[i];

        // Skip whitespace
        if (isspace(c)) {
            i++;
            continue;
        }

        // Symbols (operators, punctuation)
        if (isSymbol(c)) {
            tokens.push_back({std::string(1, c), "Symbol"});
            i++;
            continue;
        }

        // Numbers
        if (isdigit(c)) {
            std::string num;
            while (i < n && isdigit(code[i])) {
                num += code[i++];
            }
            tokens.push_back({num, "Number"});
            continue;
        }

        // Identifiers or keywords
        if (isalpha(c)) {
            std::string word;
            while (i < n && (isalnum(code[i]) || code[i] == '_')) {
                word += code[i++];
            }
            if (keywords.find(word) != keywords.end()) {
                tokens.push_back({word, "Keyword"});
            } else {
                tokens.push_back({word, "Identifier"});
            }
            continue;
        }

        // Strings (e.g., "Namaste")
        if (c == '"') {
            std::string str;
            str += c; // starting quote
            i++;
            while (i < n && code[i] != '"') {
                str += code[i++];
            }
            if (i < n) {
                str += code[i++]; // ending quote
            }
            tokens.push_back({str, "String"});
            continue;
        }

        // Unknown character
        tokens.push_back({std::string(1, c), "Unknown"});
        i++;
    }

    return tokens;
}

// Read file into string
std::string readDivyaFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filename << "\n";
        exit(1);
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// Write tokens to file
void write_tokens(const std::string& filename,std::vector<std::pair<std::string,std::string>>& tokens) {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not open file " << filename << " for writing.\n";
        return;
    }

    for(auto token : tokens) {
        outFile << token.first << "," << token.second << "\n";
    }
    outFile.close();
}
