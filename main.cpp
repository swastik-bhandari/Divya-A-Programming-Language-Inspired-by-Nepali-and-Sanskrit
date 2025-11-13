#include "Lexer/divya_lexer.h"
#include "Parser/divya_parser.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

int main() {

    ///////////// tokenization ////////////////
  std::string filename = "divya_source_code.div";
    std::string code = readDivyaFile(filename);

    auto tokens_lexer = tokenize(code);
    write_tokens("tokens.div",tokens_lexer);

    ////////// Parsing /////////////////
    auto tokens_parser = readTokens("tokens.div");
    Parser parser(tokens_parser);
    auto ast = parser.parseProgram();

    std::ofstream outFile("executable.cpp");
    if (!outFile.is_open()) { std::cerr << "Cannot open output file\n"; exit(1); }
    generateCode(ast, outFile);
    outFile.close();

    return 0;

}
