#include <iostream>
#include <stack>
#include <string>

int main() {
    std::stack<char> s;
    std::string exp;
    std::cout << "Enter expression: " << std::endl;
    std::cin >> exp;

    for (int i = 0; i < exp.length(); i++) {
        if (exp[i] == '(') {
            s.push(exp[i]);  // Push open brackets onto the stack
        }
        else if (exp[i] == ')') {
            if (s.empty()) {  // If stack is empty and you encounter a closing bracket, it's unbalanced
                std::cout << "Brackets are not balanced." << std::endl;
                return 1;
            }
            s.pop();  // If a closing bracket is found, pop the matching open bracket
        }
    }

    // After the loop, check if the stack is empty (all open brackets should be closed)
    if (s.empty()) {
        std::cout << "Brackets are balanced." << std::endl;
    }
    else {
        std::cout << "Brackets are not balanced." << std::endl;
    }

    return 0;
}
