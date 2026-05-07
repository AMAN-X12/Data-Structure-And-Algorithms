#include <iostream>
#include <string>
#include <stack>
#include <cmath>

bool chkvalidation(std::string& obj) {
    std::stack <char> list;
    char ch;
    char prev = '\0';
    for (int i = 0; obj[i] != '\0'; i++) {
        ch = obj[i];
        if (isalpha(obj[i]))
            throw("alphabets not allowed");

        // checking if it is valid number or operator or a alphabet
        if (isdigit(ch) || ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '(' || ch == ')') {
            // checking for parentheses
            if (ch == '(')
                list.push('(');
            else if (ch == ')') {
                if (!(list.empty()) && list.top() == '(')
                    list.pop();
                else
                    throw("exception occur as brackets are unbalanced");
            }

            // now checking for operators if they are not in form ++  or before number at start 
            if (i == 0 && (ch == '+' || ch == '-' || ch == '*' || ch == '/'))   // if exists at start as +2
                throw ("invalid operators sequence");
            else if ((prev == '+' || prev == '*' || prev == '-' || prev == '/') && (ch == '+' || ch == '-' || ch == '*' || ch == '/')) {
                throw ("invalid operators sequence");
            }
            prev = ch;  // updating the previous one operator or operand
        }
    }
    return list.empty();  // returns true if no unbalanced parentheses
}

bool isOperator(std::string& c) {
    return c == "+" || c == "-" || c == "*" || c == "/" || c == "^";
}

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

int precedenceChk(std::string& c) {
    return (c == "^" ? 3 : (c == "/" || c == "*") ? 2 : (c == "+" || c == "-") ? 1 : 0);
}

std::string infixToPostfix(char* ar[], int argc) {
    std::stack<std::string> obj;
    std::string postfix = "";
    for (int i = 1; i < argc; i++) {
        std::string c = ar[i];
        if (isOperator(c)) {
            while (!obj.empty() && precedenceChk(obj.top()) >= precedenceChk(c)) {
                postfix = postfix + obj.top();
                postfix += " ";
                obj.pop();
            }
            obj.push(c);  // Push the operator after handling higher precedence operators
        }
        else if (c == "(") {
            obj.push(c);
        }
        else if (c == ")") {
            while (!obj.empty() && obj.top() != "(") {
                postfix += obj.top();
                postfix += " ";
                obj.pop();
            }
            if (!obj.empty()) obj.pop();  // Pop the '('
        }
        else {
            postfix += c + " ";  // Operand (number) to the postfix expression
        }
    }
    while (!obj.empty()) {
        postfix += obj.top() + " ";
        obj.pop();
    }
    return postfix;
}

void calculator(std::string& postfix) {
    std::string number = "";
    double result = 0;
    std::stack <double> obj;
    for (int i = 0; i < postfix.length(); i++) {
        char c = postfix[i];
        if (isOperator(c)) {
            if (obj.size() < 2) {
                std::cout << "Error: Insufficient values for operation" << std::endl;
                return;
            }
            double num2 = obj.top();
            obj.pop();
            double num1 = obj.top();
            obj.pop();
            switch (c) {
            case '+': result = num1 + num2; break;
            case '-': result = num1 - num2; break;
            case '*': result = num1 * num2; break;
            case '/':
                if (num2 == 0) {
                    std::cout << "Error: Division by zero" << std::endl;
                    return;
                }
                result = num1 / num2; break;
            case '^': result = pow(num1, num2); break;
            default: std::cout << "Unknown operator!" << std::endl; return;
            }
            obj.push(result);
        }
        else if (isdigit(c) || c == '.') {  // Handle the number (operand)
            number += c;
            if (i == postfix.length() - 1 || !isdigit(postfix[i + 1]) && postfix[i + 1] != '.') {
                obj.push(stod(number));
                number = "";  // Reset the number string
            }
        }
    }
    if (obj.size() == 1) {
        std::cout << "The overall result is " << obj.top() << std::endl;
    }
    else {
        std::cout << "Error: Invalid postfix expression" << std::endl;
    }
}

int main(int argc, char* ar[]) {
    if (argc <= 1) {
        std::cout << "Error: No equation provided" << std::endl;
        return 1;
    }

    std::string equation = "";
    for (int i = 1; i < argc; i++) {
        equation += ar[i];  // Concatenating all arguments into one string
    }

    try {
        if (chkvalidation(equation)) {  // Validating equation
            std::string finalExpressionOfPostfix = infixToPostfix(ar, argc);
            std::cout << "Final postfix expression: " << finalExpressionOfPostfix << std::endl;
            calculator(finalExpressionOfPostfix);
        }
    }
    catch (const char* msg) {
        std::cout << "Error: " << msg << std::endl;
    }

    return 0;
}
