#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <cstdio>
#include <cstdlib>

#include "ast.h"

static int Interpret(ASTNode* node) {
    if (node == nullptr) {
        fprintf(stderr, "null node\n");
        exit(1);
    }

    int left, right;
    if (node->GetLeft() != nullptr) {
        left = Interpret(node->GetLeft());
    }
    if (node->GetRight() != nullptr) {
        right = Interpret(node->GetRight());
    }

    // for debugging
    static const char* ASTNodeTypeStr[] = {"+", "-", "*", "/", "INT"};
    if (node->GetType() == ASTNodeType::INT) {
        printf("%s %d\n", ASTNodeTypeStr[static_cast<int>(node->GetType())],
               node->GetValue());
    } else {
        printf("%d %s %d\n", left,
               ASTNodeTypeStr[static_cast<int>(node->GetType())], right);
    }

    switch (node->GetType()) {
        case ASTNodeType::INT:
            return node->GetValue();
        case ASTNodeType::ADD:
            return left + right;
        case ASTNodeType::SUB:
            return left - right;
        case ASTNodeType::MUL:
            return left * right;
        case ASTNodeType::DIV: {
            if (right == 0) {
                fprintf(stderr, "division by zero\n");
                exit(1);
            }
            return left / right;
        }
        default:
            fprintf(stderr, "unknown AST operator %d\n",
                    static_cast<int>(node->GetType()));
            exit(1);
    }
}

#endif  // INTERPRETER_H
