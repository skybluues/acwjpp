#ifndef AST_H
#define AST_H

#include <cstdio>
#include <cstdlib>

#include "token.h"

enum Operator { ADD, SUB, MUL, DIV, NUM, END };

enum Precedence { None = 0, ADD_SUB, MUL_DIV };

Precedence GetPrecedence(Operator op) {
    switch (op) {
        case ADD:
        case SUB:
            return ADD_SUB;
        case MUL:
        case DIV:
            return MUL_DIV;
        default:
            return None;
    }
}

struct ASTNode {
    Operator op;
    ASTNode* left;
    ASTNode* right;
    int value;
};

Operator TokenToOperator(TokenType type) {
    switch (type) {
        case TokenType::PLUS:
            return ADD;
        case TokenType::MINUS:
            return SUB;
        case TokenType::STAR:
            return MUL;
        case TokenType::SLASH:
            return DIV;
        case TokenType::NUM:
            return NUM;
        case TokenType::END_OF_FILE:
            return END;

        default:
            fprintf(stderr, "invalid token type %d\n", static_cast<int>(type));
            exit(1);
    }
}

ASTNode* MakeASTNode(ASTNode* left, ASTNode* right, Token token) {
    if (token.type == TokenType::NUM)
        return new ASTNode{NUM, nullptr, nullptr, token.value};
    else {
        switch (token.type) {
            case TokenType::PLUS:
                return new ASTNode{ADD, left, right, 0};
            case TokenType::MINUS:
                return new ASTNode{SUB, left, right, 0};
            case TokenType::STAR:
                return new ASTNode{MUL, left, right, 0};
            case TokenType::SLASH:
                return new ASTNode{DIV, left, right, 0};

            default:
                fprintf(stderr, "invalid token type %d\n",
                        static_cast<int>(token.type));
                exit(1);
        }
    }
}

#endif  // AST_H
