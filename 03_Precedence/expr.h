#ifndef EXPR_H
#define EXPR_H

#include "ast.h"
#include "lexer.h"
#include "token.h"

class Parser {
public:
    Parser(Lexer* lexer) : lexer_(lexer) {}

    ASTNode* Parse(Precedence prec) {
        if (lexer_->Peek().type == TokenType::END_OF_FILE) {
            fprintf(stderr, "invalid expression\n");
            exit(1);
        }
        ASTNode* left = Primary();
        Token token = lexer_->Peek();
        Operator op = TokenToOperator(token.type);
        while (GetPrecedence(op) > prec) {
            lexer_->Consume();
            ASTNode* right = Parse(GetPrecedence(op));
            left = MakeASTNode(left, right, token);
            token = lexer_->Peek();
            op = TokenToOperator(token.type);
        }
        return left;
    }

private:
    ASTNode* Primary() {
        Token token = lexer_->Consume();
        if (token.type != TokenType::NUM) {
            fprintf(stderr, "invalid expression\n");
            exit(1);
        }
        return MakeASTNode(nullptr, nullptr, token);
    }

    Lexer* lexer_;
};

#endif  // EXPR_H
