#include <cctype>
#include <iostream>
#include <stack>
#include <string>

using namespace std;

int precedence(char op) {
    switch (op) {
        case '^':
            return 3;
        case '*':
        case '/':
        case '%':
            return 2;
        case '+':
        case '-':
            return 1;
        default:
            return 0;
    }
}

bool isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%' || ch == '^';
}

bool isRightAssociative(char op) {
    return op == '^';
}

bool infixToPostfix(const string& infix, string& postfix, string& error) {
    stack<char> ops;
    postfix.clear();

    for (char ch : infix) {
        if (isspace(static_cast<unsigned char>(ch))) {
            continue;
        }

        if (isalnum(static_cast<unsigned char>(ch))) {
            postfix.push_back(ch);
        } else if (ch == '(') {
            ops.push(ch);
        } else if (ch == ')') {
            while (!ops.empty() && ops.top() != '(') {
                postfix.push_back(ops.top());
                ops.pop();
            }
            if (ops.empty()) {
                error = "Mismatched closing parenthesis ')'.";
                return false;
            }
            ops.pop();
        } else if (isOperator(ch)) {
            while (!ops.empty() && ops.top() != '(' &&
                   (precedence(ops.top()) > precedence(ch) ||
                    (precedence(ops.top()) == precedence(ch) && !isRightAssociative(ch)))) {
                postfix.push_back(ops.top());
                ops.pop();
            }
            ops.push(ch);
        } else {
            error = string("Invalid character in expression: ") + ch;
            return false;
        }
    }

    while (!ops.empty()) {
        if (ops.top() == '(') {
            error = "Mismatched opening parenthesis '('.";
            return false;
        }
        postfix.push_back(ops.top());
        ops.pop();
    }

    return true;
}

int main() {
    string infix, postfix, error;
    cout << "Enter infix expression (single-character operands): ";
    getline(cin, infix);

    if (infixToPostfix(infix, postfix, error)) {
        cout << "Postfix expression: " << postfix << "\n";
    } else {
        cout << "Error: " << error << "\n";
        return 1;
    }

    return 0;
}
