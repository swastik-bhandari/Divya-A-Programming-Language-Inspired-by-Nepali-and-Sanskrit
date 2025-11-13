#include "divya_parser.h"
#include <sstream>
#include <cstdlib>

std::vector<Token> readTokens(const std::string& filename) {
    std::vector<Token> tokens;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Cannot open tokens file.\n";
        exit(1);
    }

    std::string line;
    while (getline(file, line)) {
        std::stringstream ss(line);
        std::string value, type;
        if (getline(ss, value, ',') && getline(ss, type, ',')) {
            tokens.push_back({value, type});
        }
    }
    return tokens;
}

// Parser implementations
Parser::Parser(const std::vector<Token>& t) : tokens(t), pos(0) {}
Token Parser::current() { return pos < tokens.size() ? tokens[pos] : Token{"", ""}; }
void Parser::advance() { if (pos < tokens.size()) pos++; }
bool Parser::match(const std::string& val) {
    if (current().first == val) { advance(); return true; }
    return false;
}

ASTNodePtr Parser::parseFactor() {
    Token tok = current();
    if (tok.second == "Number") { advance(); return std::make_shared<ASTNode>(NodeType::Number, tok.first); }
    if (tok.second == "Identifier") { advance(); return std::make_shared<ASTNode>(NodeType::Identifier, tok.first); }
    if (tok.first == "(") { 
        advance(); 
        ASTNodePtr expr = parseExpression(); 
        if (!match(")")) { std::cerr << "Expected )\n"; exit(1); }
        return expr;
    }
    std::cerr << "Unexpected token: " << tok.first << "\n"; exit(1);
    return nullptr;
}

ASTNodePtr Parser::parseTerm() {
    ASTNodePtr node = parseFactor();
    while (current().first == "*" || current().first == "/") {
        std::string op = current().first;
        advance();
        ASTNodePtr right = parseFactor();
        auto binNode = std::make_shared<ASTNode>(NodeType::BinaryExpr, op);
        binNode->children.push_back(node);
        binNode->children.push_back(right);
        node = binNode;
    }
    return node;
}

ASTNodePtr Parser::parseExpression() {
    ASTNodePtr node = parseTerm();
    while (current().first == "+" || current().first == "-") {
        std::string op = current().first;
        advance();
        ASTNodePtr right = parseTerm();
        auto binNode = std::make_shared<ASTNode>(NodeType::BinaryExpr, op);
        binNode->children.push_back(node);
        binNode->children.push_back(right);
        node = binNode;
    }
    return node;
}

ASTNodePtr Parser::parseVarDecl() {
    advance(); // skip 'sankhya'
    std::string varName = current().first;
    advance(); // skip identifier
    if (!match("=")) { std::cerr << "Expected =\n"; exit(1); }
    ASTNodePtr expr = parseExpression();
    if (!match(";")) { std::cerr << "Expected ;\n"; exit(1); }
    auto varNode = std::make_shared<ASTNode>(NodeType::VarDecl, varName);
    varNode->children.push_back(expr);
    return varNode;
}

ASTNodePtr Parser::parsePrint() {
    advance(); // skip 'vhana'
    ASTNodePtr expr = parseExpression();
    if (!match(";")) { std::cerr << "Expected ;\n"; exit(1); }
    auto printNode = std::make_shared<ASTNode>(NodeType::Print, "vhana");
    printNode->children.push_back(expr);
    return printNode;
}

ASTNodePtr Parser::parseProgram() {
    auto program = std::make_shared<ASTNode>(NodeType::Program, "Program");
    while (pos < tokens.size()) {
        Token tok = current();
        if (tok.first == "sankhya" && tok.second == "Keyword") program->children.push_back(parseVarDecl());
        else if (tok.first == "vhana" && tok.second == "Keyword") program->children.push_back(parsePrint());
        else { std::cerr << "Unexpected token: " << tok.first << "\n"; exit(1); }
    }
    return program;
}

// Code generator implementations
void generateExpr(const ASTNodePtr& node, std::ostream& out) {
    if (node->type == NodeType::Number || node->type == NodeType::Identifier) {
        out << node->value;
    } else if (node->type == NodeType::BinaryExpr) {
        out << "(";
        generateExpr(node->children[0], out);
        out << " " << node->value << " ";
        generateExpr(node->children[1], out);
        out << ")";
    }
}

void generateCode(const ASTNodePtr& node, std::ostream& out) {
    switch(node->type) {
        case NodeType::Program:
            out << "#include <iostream>\n\nint main() {\n";
            for(auto& child : node->children) generateCode(child, out);
            out << "    return 0;\n}\n";
            break;
        case NodeType::VarDecl:
            out << "    int " << node->value << " = ";
            generateExpr(node->children[0], out);
            out << ";\n";
            break;
        case NodeType::Print:
            out << "    std::cout << ";
            generateExpr(node->children[0], out);
            out << " << std::endl;\n";
            break;
        default:
            break;
    }
}
