#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "expr.h"

int Interpret(ASTNode* node) {
    if (node == nullptr) return 0;
    if (node->op == Operator::NUM) {
        return node->value;
    } else {
        ASTNode* left = node->left;
        ASTNode* right = node->right;
        int val = 0;
        switch (node->op) {
            case Operator::ADD:
                val = Interpret(left) + Interpret(right);
                break;
            case Operator::SUB:
                val = Interpret(left) - Interpret(right);
                break;
            case Operator::MUL:
                val = Interpret(left) * Interpret(right);
                break;
            case Operator::DIV:
                val = Interpret(left) / Interpret(right);
                break;
            default:
                fprintf(stderr, "invalid astnode\n");
                exit(1);
        }
        return val;
    }
}

#endif  // INTERPRETER_H
