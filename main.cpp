#include <iostream>
#include <string>
#include <cctype>
#include <stdexcept>
using namespace std;

// Лексичний аналіз
enum TokenType {
    NUMBER, PLUS, MINUS, MUL, DIV, LPAREN, RPAREN, END
};

struct Token {
    TokenType type;
    double value;
};

class Lexer {
    string text;
    size_t pos;
public:
    Lexer(const string& src) : text(src), pos(0) {}

    Token getNextToken() {
        while (pos < text.size() && isspace(text[pos])) pos++;

        if (pos >= text.size()) return { END, 0 };

        char c = text[pos];

        if (isdigit(c)) {
            double num = 0;
            while (pos < text.size() && isdigit(text[pos])) {
                num = num * 10 + (text[pos] - '0');
                pos++;
            }
            return { NUMBER, num };
        }

        pos++;
        switch (c) {
            case '+': return { PLUS, 0 };
            case '-': return { MINUS, 0 };
            case '*': return { MUL, 0 };
            case '/': return { DIV, 0 };
            case '(': return { LPAREN, 0 };
            case ')': return { RPAREN, 0 };
            default:
                throw runtime_error(string("Unknown character: ") + c);
        }
    }
};

// Синтаксичний аналізатор (рекурсивний спуск)
class Parser {
    Lexer lexer;
    Token current;
public:
    Parser(const string& src) : lexer(src) {
        current = lexer.getNextToken();
    }

    void eat(TokenType type) {
        if (current.type == type)
            current = lexer.getNextToken();
        else
            throw runtime_error("Syntax error");
    }

    
    double expr() {
        double result = term();
        while (current.type == PLUS || current.type == MINUS) {
            if (current.type == PLUS) {
                eat(PLUS);
                result += term();
            } else {
                eat(MINUS);
                result -= term();
            }
        }
        return result;
    }

    double term() {
        double result = factor();
        while (current.type == MUL || current.type == DIV) {
            if (current.type == MUL) {
                eat(MUL);
                result *= factor();
            } else {
                eat(DIV);
                double denom = factor();
                if (denom == 0) throw runtime_error("Division by zero");
                result /= denom;
            }
        }
        return result;
    }

    
    double factor() {
        if (current.type == NUMBER) {
            double val = current.value;
            eat(NUMBER);
            return val;
        }
        else if (current.type == LPAREN) {
            eat(LPAREN);
            double val = expr();
            eat(RPAREN);
            return val;
        }
        else if (current.type == MINUS) {
            eat(MINUS);
            return -factor();
        }
        else {
            throw runtime_error("Unexpected token");
        }
    }
};


int main() {
    cout << "Enter expression (or empty line to quit):\n";

    string line;
    while (true) {
        cout << "> ";
        if (!getline(cin, line) || line.empty()) break;

        try {
            Parser parser(line);
            double result = parser.expr();
            cout << "Result = " << result << endl;
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << endl;
        }
    }

    return 0;
}
