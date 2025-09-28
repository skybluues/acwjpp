#include "ast.h"
#include "binaryexpr.h"
#include "interpreter.h"
#include "scanner.h"

int main(int argc, char const* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }
    Scanner scanner;
    scanner.Init(argv[1]);
    BinaryExpr be(&scanner);
    ASTNode* root = be.GenAST();
    int result = Interpret(root);
    printf("result = %d\n", result);
    return 0;
}
