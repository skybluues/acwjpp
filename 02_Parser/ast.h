#ifndef AST_H
#define AST_H

enum class ASTNodeType { ADD, SUB, MUL, DIV, INT };

class ASTNode {
public:
    ASTNode(ASTNodeType t, int val);
    ASTNode(ASTNodeType t, ASTNode* l, int val);
    ASTNode(ASTNodeType t, ASTNode* l, ASTNode* r, int val);
    ~ASTNode();

    ASTNodeType GetType() const;
    int GetValue() const;  // Only valid if type is NUM
    ASTNode* GetLeft() const;
    ASTNode* GetRight() const;

private:
    ASTNodeType type_;
    int value_;  // Only used if type is NUM
    ASTNode* left_;
    ASTNode* right_;
};

#endif  // AST_H
