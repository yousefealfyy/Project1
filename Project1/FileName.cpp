#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <vector>

using namespace std;

enum class T { Identifier, IntegerLiteral, Operator, Parenthesis, Braces, Keyword, ComparisonOperator, Semicolon, EndOfFile };

struct Token {
    T type;
    string value;
    int code;

    Token(T t, const string& v, int c) : type(t), value(v), code(c) {}
};

class Lexer {
public:
    Lexer(const string& in) : input(in), pos(0), codeGen(1000) {
        srand(static_cast<unsigned int>(time(0)));
    }

    vector<Token> tokenize() {
        vector<Token> tokens;
        Token token = getNextToken();
        while (token.type != T::EndOfFile) {
            tokens.push_back(token);
            token = getNextToken();
        }
        tokens.push_back(token);
        return tokens;
    }

private:
    string input;
    size_t pos;
    int codeGen;

    Token getNextToken() {
        skipWhitespace();
        if (pos >= input.length()) {
            return Token(T::EndOfFile, "EOF", genCode());
        }

        char c = input[pos];
        string val = "";

        if (isalpha(c)) {
            while (isalnum(c)) {
                val += c;
                c = input[++pos];
            }
            return (val == "if" || val == "while")
                ? Token(T::Keyword, val, genCode())
                : Token(T::Identifier, val, genCode());
        }

        if (isdigit(c)) {
            while (isdigit(c)) {
                val += c;
                c = input[++pos];
            }
            return Token(T::IntegerLiteral, val, genCode());
        }

        if (c == '<' || c == '>') {
            val += c;
            c = input[++pos];
            if (c == '=') {
                val += c;
                pos++;
                return Token(T::ComparisonOperator, val, genCode());
            }
            return Token(T::ComparisonOperator, val, genCode());
        }

        if (strchr("+-*/=^", c)) {
            val += c;
            pos++;
            return Token(T::Operator, val, genCode());
        }

        if (c == '(' || c == ')') {
            val += c;
            pos++;
            return Token(T::Parenthesis, val, genCode());
        }

        if (c == '{' || c == '}') {
            val += c;
            pos++;
            return Token(T::Braces, val, genCode());
        }

        if (c == ';') {
            val += c;
            pos++;
            return Token(T::Semicolon, val, genCode());
        }

        pos++;
        return getNextToken();
    }
    void skipWhitespace() {
        while (pos < input.length() && isspace(input[pos])) {
            pos++;
        }
    }

    int genCode() {
        return 1000 + rand() % 1000;
    }
};

string tokenToString(T type) {
    switch (type) {
    case T::Identifier: return "Identifier";
    case T::IntegerLiteral: return "IntegerLiteral";
    case T::Operator: return "Operator";
    case T::Parenthesis: return "Parenthesis";
    case T::Braces: return "Braces";
    case T::Keyword: return "Keyword";
    case T::ComparisonOperator: return "ComparisonOperator";
    case T::Semicolon: return "Semicolon";
    case T::EndOfFile: return "EndOfFile";
    default: return "Unknown";
    }
}

int main() {
    string input = "if (x >= 10) { sum = x + 5; }";
    Lexer lexer(input);
    vector<Token> tokens = lexer.tokenize();

    cout << left << setw(20) << "Token"
        << setw(22) << "Type"
        << setw(12) << "Token Code" << endl;
    cout << string(54, '-') << endl;

    for (const auto& token : tokens) {
        cout << setw(20) << token.value
            << setw(22) << tokenToString(token.type)
            << token.code << endl;
    }

    return 0;
}