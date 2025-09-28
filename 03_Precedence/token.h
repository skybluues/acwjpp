#ifndef TOKEN_H
#define TOKEN_H

enum class TokenType { NUM, PLUS, MINUS, STAR, SLASH, END_OF_FILE };

struct Token {
    TokenType type;
    int value;
};

#endif  // TOKEN_H
