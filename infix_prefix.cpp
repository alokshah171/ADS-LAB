#include <algorithm>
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

bool infixToPrefix(const string& infix, string& prefix, string& error) {
    string reversed;
    reversed.reserve(infix.size());

    for (auto it = infix.rbegin(); it != infix.rend(); ++it) {
        char ch = *it;
        if (isspace(static_cast<unsigned char>(ch))) {
            continue;
        }
        if (ch == '(') {
            reversed.push_back(')');
        } else if (ch == ')') {
            reversed.push_back('(');
        } else {
            reversed.push_back(ch);
        }
    }

    stack<char> ops;
    string temp;

    for (char ch : reversed) {
        if (isalnum(static_cast<unsigned char>(ch))) {
            temp.push_back(ch);
        } else if (ch == '(') {
            ops.push(ch);
        } else if (ch == ')') {
            while (!ops.empty() && ops.top() != '(') {
                temp.push_back(ops.top());
                ops.pop();
            }
            if (ops.empty()) {
                error = "Mismatched parenthesis.";
                return false;
            }
            ops.pop();
        } else if (isOperator(ch)) {
            while (!ops.empty() && ops.top() != '(' &&
                   (precedence(ops.top()) > precedence(ch) ||
                    (precedence(ops.top()) == precedence(ch) && isRightAssociative(ch)))) {
                temp.push_back(ops.top());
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
            error = "Mismatched parenthesis.";
            return false;
        }
        temp.push_back(ops.top());
        ops.pop();
    }

    reverse(temp.begin(), temp.end());
    prefix = temp;
    return true;
}

int main() {
    string infix, prefix, error;
    cout << "Enter infix expression (single-character operands): ";
    getline(cin, infix);

    if (infixToPrefix(infix, prefix, error)) {
        cout << "Prefix expression: " << prefix << "\n";
    } else {
        cout << "Error: " << error << "\n";
        return 1;
    }

    return 0;
}
