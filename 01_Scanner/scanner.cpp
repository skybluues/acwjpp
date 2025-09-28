#include <fstream>
#include <string>

enum class TokenType { PLUS, MINUS, STAR, SLASH, INTLIT };

struct Token {
    TokenType type;
    int value;
};

class Scanner {
public:
    Scanner() = default;
    ~Scanner() {
        if (ifs_.is_open()) ifs_.close();
    }

    bool Init(const std::string &filename) {
        ifs_.open(filename);
        return ifs_.is_open();
    }

    bool Scan(Token &token) {
        bool ret = true;
        char ch = SkipSpace();
        switch (ch) {
            case EOF:
                ret = false;
                break;
            case '+':
                token.type = TokenType::PLUS;
                break;
            case '-':
                token.type = TokenType::MINUS;
                break;
            case '*':
                token.type = TokenType::STAR;
                break;
            case '/':
                token.type = TokenType::SLASH;
                break;

            default:
                if (isdigit(ch)) {
                    token.type = TokenType::INTLIT;
                    token.value = ScanInt(ch);
                } else {
                    fprintf(stderr, "unknown input char [%c]\n", ch);
                    ret = false;
                }
                break;
        }

        return ret;
    }

private:
    char SkipSpace() {
        char ch = ifs_.get();
        while (ch == ' ' || ch == '\n' || ch == '\t' || ch == '\r' ||
               ch == '\f') {
            ch = ifs_.get();
        }
        return ch;
    }

    int ScanInt(char ch) {
        std::string num(1, ch);
        while (isdigit(ch = ifs_.get())) {
            num += ch;
        }
        ifs_.unget();
        return std::stoi(num);
    }

    std::ifstream ifs_;
};

static std::string TokenTypeToStr(TokenType type) {
    std::string ret = "";
    switch (type) {
        case TokenType::PLUS:
            ret = "+";
            break;
        case TokenType::MINUS:
            ret = "-";
            break;
        case TokenType::STAR:
            ret = "*";
            break;
        case TokenType::SLASH:
            ret = "/";
            break;
        case TokenType::INTLIT:
            ret = "int";
            break;

        default:
            break;
    }
    return ret;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }

    Scanner scanner;
    if (!scanner.Init(argv[1])) {
        fprintf(stderr, "open file [%s] failed\n", argv[1]);
        return 1;
    }

    Token token;
    while (scanner.Scan(token)) {
        printf("%s", TokenTypeToStr(token.type).c_str());
        if (token.type == TokenType::INTLIT) {
            printf(", %d", token.value);
        }
        printf("\n");
    }

    return 0;
}
