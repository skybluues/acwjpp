#include "ast.h"

ASTNode::ASTNode(ASTNodeType t, int val)
    : type_(t), value_(val), left_(nullptr), right_(nullptr) {}

ASTNode::ASTNode(ASTNodeType t, ASTNode* l, int val)
    : type_(t), value_(val), left_(l), right_(nullptr) {}

ASTNode::ASTNode(ASTNodeType t, ASTNode* l, ASTNode* r, int val)
    : type_(t), value_(val), left_(l), right_(r) {}

ASTNode::~ASTNode() {}

ASTNodeType ASTNode::GetType() const { return type_; }

int ASTNode::GetValue() const { return value_; }

ASTNode* ASTNode::GetLeft() const { return left_; }

ASTNode* ASTNode::GetRight() const { return right_; }
