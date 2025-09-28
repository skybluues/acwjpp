#ifndef SCANNER_H
#define SCANNER_H

#include <fstream>
#include <string>

enum class TokenType { PLUS, MINUS, STAR, SLASH, INTLIT, EOF_TOKEN };

struct Token {
    TokenType type;
    int value;
};

class Scanner {
public:
    Scanner();
    ~Scanner();
    bool Init(const std::string &filename);
    void Scan(Token &token);

private:
    char SkipSpace();
    int ScanInt(char ch);
    std::ifstream ifs_;
};

#endif  // SCANNER_H
