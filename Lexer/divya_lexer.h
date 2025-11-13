#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
#include <unordered_set>
#include <utility> // for std::pair

// List of Divya keywords
extern std::unordered_set<std::string> keywords;

// Check if character is a symbol
bool isSymbol(char c);

// Trim whitespace from start and end (optional, for debug)
std::string trim(const std::string& str);

// Simple lexer: returns vector of token pairs (value, type)
std::vector<std::pair<std::string, std::string>> tokenize(const std::string& code);

// Read file into string
std::string readDivyaFile(const std::string& filename);

// Write tokens to file
void write_tokens(const std::string& filename, std::vector<std::pair<std::string,std::string>>& tokens);
