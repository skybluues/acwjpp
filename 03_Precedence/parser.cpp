#include "expr.h"
#include "interpreter.h"

int main(int argc, char const* argv[]) {
    std::string fname = argv[1];
    Lexer lexer(fname);
    Parser parser(&lexer);
    ASTNode* ast = parser.Parse(Precedence::None);
    int val = Interpret(ast);
    printf("%d\n", val);
    return 0;
}
