#include "scanner.h"

#include <cstdio>

Scanner::Scanner() = default;

Scanner::~Scanner() {
    if (ifs_.is_open()) ifs_.close();
}

bool Scanner::Init(const std::string &filename) {
    ifs_.open(filename);
    return ifs_.is_open();
}

void Scanner::Scan(Token &token) {
    char ch = SkipSpace();
    switch (ch) {
        case EOF:
            token.type = TokenType::EOF_TOKEN;
            break;
        case '+':
            token.type = TokenType::PLUS;
            break;
        case '-':
            token.type = TokenType::MINUS;
            break;
        case '*':
            token.type = TokenType::STAR;
            break;
        case '/':
            token.type = TokenType::SLASH;
            break;
        default:
            if (isdigit(static_cast<unsigned char>(ch))) {
                token.type = TokenType::INTLIT;
                token.value = ScanInt(ch);
            } else {
                fprintf(stderr, "unknown input char [%c]\n", ch);
                exit(1);
            }
            break;
    }
}

char Scanner::SkipSpace() {
    char ch = ifs_.get();
    while (ch == ' ' || ch == '\n' || ch == '\t' || ch == '\r' || ch == '\f') {
        ch = ifs_.get();
    }
    return ch;
}

int Scanner::ScanInt(char ch) {
    std::string num(1, ch);
    while (isdigit(static_cast<unsigned char>(ch = ifs_.get()))) {
        num += ch;
    }
    ifs_.unget();
    return std::stoi(num);
}
