#ifndef LEXER_H
#define LEXER_H

#include <fstream>
#include <optional>
#include <string>

#include "token.h"

class Lexer {
public:
    Lexer(const std::string& filename) {
        fs_.open(filename);
        if (!fs_.is_open()) {
            fprintf(stderr, "can not open the file %s\n", filename.c_str());
        }
    }

    ~Lexer() {
        if (fs_.is_open()) {
            fs_.close();
        }
    }

    Token Consume() {
        Token ret;
        if (cache_.has_value()) {
            ret = cache_.value();
            cache_.reset();
        } else {
            ret = Next();
        }
        return ret;
    }

    Token Peek() {
        if (cache_.has_value()) {
            return cache_.value();
        } else {
            Token token = Next();
            cache_ = token;
            return token;
        }
    }

private:
    Token Next() {
        char c = fs_.get();
        while (std::isspace(c)) {
            c = fs_.get();
        }
        if (fs_.eof()) {
            return Token{TokenType::END_OF_FILE, 0};
        }
        switch (c) {
            case '+':
                return Token{TokenType::PLUS, 0};
            case '-':
                return Token{TokenType::MINUS, 0};
            case '*':
                return Token{TokenType::STAR, 0};
            case '/':
                return Token{TokenType::SLASH, 0};
            default:
                if (std::isdigit(c)) {
                    int n = 0;
                    while (std::isdigit(c)) {
                        n = n * 10 + (c - '0');
                        c = fs_.get();
                    }
                    fs_.unget();
                    return Token{TokenType::NUM, n};
                } else {
                    fprintf(stderr, "invalid char %c\n", c);
                    exit(1);
                }
        }
    }

    std::ifstream fs_;
    std::optional<Token> cache_;
};

#endif  // LEXER_H
