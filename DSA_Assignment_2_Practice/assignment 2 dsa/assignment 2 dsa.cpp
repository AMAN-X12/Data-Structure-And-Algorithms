// assignment 2 dsa.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include<string>
#include<stack>
bool chkvalidation(std::string& obj) {
	std::stack < char > list;
	char ch;
	char prev= '\0';
	for (int i = 0;obj[i] != '\0';i++) {
		ch = obj[i];
		if (isalpha(obj[i]))
			throw("alphabets not allowed");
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
bool isopertaor(std::string& c) {
	return c == "+" || c == "-" || c == "*" || c == "/" || c == "^";
}
bool isopertaor(char c) {
	return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

int precedenceChk(std::string& c) {
	return (c == "^" ? 3 : (c == "/" || c == "*") ? 2 : (c == "+" || c == "-") ? 1 : 0);
}
std::string  infixToPostfix(char* ar[],int argc) {
	std::stack<std::string>obj;
	std::string postfix = "";
	for (int i = 1;i<argc;i++) {
		std::string c = ar[i];
		if (isopertaor(c)) {
			while (!obj.empty() && (precedenceChk(obj.top()) >= (precedenceChk(c)))) {
				postfix = postfix + obj.top();
				postfix += " ";
				obj.pop();
			}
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
			if (!obj.empty()) 
				obj.pop();
		}
		else    // at this point we only left operands 
		{ 
			obj.push(c);
			
		}
			
}
	while (!(obj.empty()))
	{
		postfix += obj.top();
		postfix += " ";
		obj.pop();
	}
	return postfix;
}



void calculator(std::string& postfix) {
	std::string number="";
	double result = 0;
	std::stack <int>obj;
	for (int i = 0;i < postfix.length();i++) {
	char c = postfix[i];
	if (isopertaor(c)) {
		int num2 = obj.top();
		obj.pop();
		int num1 = obj.top();
			obj.pop();
			switch (c) {
			case '+':
				result = num1 + num2;
				obj.push(result);
				break;
			case '-':
				result = num1 - num2;
				obj.push(result);
				break;
			case '*':
				result = num1 * num2;
				obj.push(result);
			case '/':
				result = num1 / num2;
				obj.push(result);
				break;
			case '^':
				result = pow(num1,num2);
				obj.push(result);
				break;
				

			}
		}
	else {
		while (!obj.empty() && postfix[i] != ' ') {
				number = number + postfix[i];
				i++;
			}
		obj.push(stoi(number));
	}
	}
	std::cout << "the overall result is " << obj.top() << std::endl;
	obj.pop();
}
int main(int argc, char* ar[])
{
	std::string equation="";
	for (int i = 1; i < argc;i++) {
		equation += ar[i];                   // putting from array of strings to a single string 
	}
	if (chkvalidation(equation)) {         // checkig valiadtion is true 
		std::string finalExpressionOfPostfix = infixToPostfix(ar, argc);
		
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
