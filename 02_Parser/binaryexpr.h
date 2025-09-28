#ifndef BINARYEXPR_H
#define BINARYEXPR_H

#include "ast.h"
#include "scanner.h"

class BinaryExpr {
public:
    BinaryExpr(Scanner* scanner) : scanner_(scanner) {}

    ASTNode* GenAST() {
        Token token;
        scanner_->Scan(token);
        ASTNode* left = Primary(token);
        Token op;
        scanner_->Scan(op);
        if (op.type == TokenType::EOF_TOKEN) {
            return left;
        }
        ASTNode* right = GenAST();
        return new ASTNode(TokenTypeToASTNodeType(op.type), left, right, 0);
    }

private:
    ASTNode* Primary(Token token) {
        if (token.type != TokenType::INTLIT) {
            fprintf(stderr, "invalid primary expression\n");
            exit(1);
        }
        return new ASTNode(ASTNodeType::INT, token.value);
    }

    ASTNodeType TokenTypeToASTNodeType(TokenType type) {
        switch (type) {
            case TokenType::PLUS:
                return ASTNodeType::ADD;
            case TokenType::MINUS:
                return ASTNodeType::SUB;
            case TokenType::STAR:
                return ASTNodeType::MUL;
            case TokenType::SLASH:
                return ASTNodeType::DIV;
            case TokenType::INTLIT:
                return ASTNodeType::INT;
            default:
                fprintf(stderr, "unknown token type\n");
                exit(1);
        }
    }

    Scanner* scanner_;
};

#endif  // BINARYEXPR_H
