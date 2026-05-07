// ConsoleApplication3.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include<stack>
std::string spaceremover(std::string& eq) {
    for (size_t i = 0; i < eq.length(); i++) {
        if (eq[i] == ' ') {
            eq.erase(i, 1); 
            i--; 
        }
    }
    return eq;
}
bool chkvalidation(std::string& obj) {
	std::stack < char > list;
	char ch;
	char prev = '\0';
	for (int i = 0;obj[i] != '\0';i++) {
		ch = obj[i];
		if (isalpha(obj[i]))
			throw("alphabets not allowed");
		if (!isdigit(ch) && ch != '+' && ch != '-' && ch != '*' && ch != '/' && ch != '(' && ch != ')') {
			throw (" invalid expression ");
		}


		// cheking if it is valid number or operator or a alphabet
		if (isdigit(ch) || ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '(' || ch == ')') {
			// chhecking fot paranthesis
			if (ch == '(')
				list.push('(');
			else if (ch == ')') {
				if (!(list.empty()) && list.top() == '(')
					list.pop();
				else
					throw("exception occur as brackets are unbalanced");
			}
			// now chking for operators if they arenot in form ++  or before number at start 
			if (i == 0 && (ch == '+' || ch == '-' || ch == '*' || ch == '/'))   // if exists at start as +2
				throw ("invalid operators sequence");

			else if ((prev == '+' || prev == '*' || prev == '-' || prev == '/') && (ch == '+' || ch == '-' || ch == '*' || ch == '/')) {
				throw ("invalid operators sequence");
			}


			prev = ch;  //updating the previous one operator or operand


		}

	}
	if (list.empty())
		return true;
	else
		return false;
}
int main()
{
	std::string sq = "100+2-5*(5/5-7)";
	try {
		std::cout << chkvalidation(sq) << std::endl;
	}
	catch (const char* msg) {
		std::cout << msg << std::endl;
	}
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
