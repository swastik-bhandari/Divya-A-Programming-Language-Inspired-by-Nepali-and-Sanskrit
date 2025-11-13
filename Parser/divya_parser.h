#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <memory>
#include <utility>

using Token = std::pair<std::string, std::string>;

enum class NodeType { Program, VarDecl, Print, BinaryExpr, Identifier, Number };

struct ASTNode;
using ASTNodePtr = std::shared_ptr<ASTNode>;

struct ASTNode {
    NodeType type;
    std::string value;
    std::vector<ASTNodePtr> children;
    ASTNode(NodeType t, const std::string& val) : type(t), value(val) {}
};

struct Parser {
    const std::vector<Token>& tokens;
    size_t pos;

    Parser(const std::vector<Token>& t);
    Token current();
    void advance();
    bool match(const std::string& val);

    ASTNodePtr parseFactor();
    ASTNodePtr parseTerm();
    ASTNodePtr parseExpression();
    ASTNodePtr parseVarDecl();
    ASTNodePtr parsePrint();
    ASTNodePtr parseProgram();
};

// Code generator functions
void generateExpr(const ASTNodePtr& node, std::ostream& out);
void generateCode(const ASTNodePtr& node, std::ostream& out);

// Utility function to read tokens
std::vector<Token> readTokens(const std::string& filename);