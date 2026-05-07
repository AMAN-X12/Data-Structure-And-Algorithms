// assignment 2 dsa.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include<string>
#include<stack>
#include<cmath>
#include<fstream> // we are includeing filing to use the functions M+, MR,MS

double  showPreviousResult() {
	std::ifstream f;
	f.open("result.txt");
	if (!f.is_open()) {
		std::cout << 0 << std::endl;  // at teh point when we have no result stored in a file or not even a file created so we just diplay zero as teh lst one is 0 
		return 0;
	} 
	double result;
	f >> result;
	f.close();
	return result;
	
}
void storeResult(double s) {   // this will call if user enter M+ means ad previous result to 
	std::ofstream f;
	f.open("result.txt");
	if (!f.is_open()) {
		throw("cant store results");
	
	}
	f << s; // we have stored results successfully
	f.close();
	
}
double addToMemory(double val) {
	double ansOfPrevious = showPreviousResult();
	double newVal = ansOfPrevious + val;
	storeResult(newVal);
	return newVal;
}
bool isopertaor(std::string& c) {
	return c == "+" || c == "-" || c == "*" || c == "/" || c == "^";
}
bool isOpertaor(char c) {
	return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}
bool chkvalidation(std::string& obj) {
	
	std::stack < char > list;
	char ch;
	char prev =' ';
	for (int i = 0;obj[i] != '\0';i++) {
		ch = obj[i];
		if (isalpha(obj[i]))
			throw("alphabets not allowed");
		if (!isdigit(ch) && ch != '+' && ch != '-' && ch != '*' && ch != '/' && ch != '(' && ch != ')') {
			throw (" invalid expression ");
		}
	

		// cheking if it is valid number or operator or a alphabet
		if (isdigit(ch) || ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '(' || ch == ')' || ch=='^') {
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
			if (i == 0 && (ch == '+' || ch == '-' || ch == '*' || ch == '/'  || ch=='^')) { // if exists at start as +2

				throw ("invalid operators sequence");
			}
			else if ((prev == '+' || prev == '*' || prev == '-' || prev == '/' || prev=='^') && (ch == '+' || ch == '-' || ch == '*' || ch == '/')|| ch=='^') {

				throw ("invalid operators sequence");

			}
		}
		prev = ch;   //updating the previous one operator or operand
	}
	if (list.empty())
		return true;
	else
		return false;
}


int precedenceChk(std::string& c) {
	return (c == "^" ? 3 : (c == "/" || c == "*") ? 2 : (c == "+" || c == "-") ? 1 : 0);
}
int precedenceChk(char c) {
	return (c == '^' ? 3 : (c == '/' || c == '*') ? 2 : (c == '+' || c == '-') ? 1 : 0);
}
std::string infixToPostFix(std::string& obj) {
	char c;
	std::string number = "", postfix = "";
	std::stack<char>list;
	for (int i = 0;i < obj.length();i++) {
		c = obj[i];
		if (isdigit(c)) {
			while (i < obj.length() && isdigit(obj[i])) {
				number = number + obj[i];  // we are doing to complete our number as number may exists in multiple digits 
				i++;
			}
			postfix = postfix + number;
			postfix = postfix + " ";
			number = "";
			i--;
		}
		else if (c == '(') {
			list.push(c);
		}
		else if (c == ')')
		{
			while (!list.empty() && list.top()!='(') {
				postfix += list.top();
				postfix += " ";
				list.pop();
			}
			if (!list.empty()) {
				list.pop();
			}
		}
		else if (isOpertaor(c)) {
			while (!list.empty() && precedenceChk(list.top()) >= precedenceChk(c)) {
				postfix += list.top();
				postfix += " ";
				list.pop();
			}
			list.push(c);
		}
	}
	while (!list.empty()) {
		postfix += list.top();
		postfix += " ";
		list.pop();
	}
	return postfix;
}
std::string  infixToPostfix(char* ar[], int argc) {
	std::stack<std::string>obj;
	std::string postfix = "";
	for (int i = 1;i < argc;i++) {
		std::string c = ar[i];
		if (isopertaor(c)) {
			while (!obj.empty() && precedenceChk(obj.top()) >= precedenceChk(c)) {
				
					postfix = postfix + obj.top();
					postfix += " ";
					obj.pop();
				
			}
			obj.push(c);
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
		else    
		{
			postfix += c;
			postfix += " ";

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



double calculator(std::string& postfix) {         
	std::string number = "";
	double result = 0;
	std::stack <double>obj;
	for (int i = 0;i < postfix.length();i++) {
		char c = postfix[i];
		if (isOpertaor(c)) {
			double num2 = obj.top();
			obj.pop();
			double num1 = obj.top();
			obj.pop();
			switch (c) {
			case '+': {
				result = num1 + num2;
				obj.push(result);
				break;}
			case '-':
				result = num1 - num2;
				obj.push(result);
				break;
			case '*':
				result = num1 * num2;
				obj.push(result);
				break;
			case '/':
				result = num1 / num2;
				obj.push(result);
				break;
			case '^':
				result = pow(num1, num2);
				obj.push(result);
				break;


			}
		}
		else if( isdigit(c) ){
			while (isdigit(postfix[i] ) || postfix[i]== '.') {
				
					number = number + postfix[i];
					i++;
				
			}
			i--; // cause  at this point teh i indiacets the space and outer loop auto gonna incremment it 
				obj.push(std::stod(number));
				number = ""; 
		}
	
	}if (!obj.empty()) {
		result = obj.top();
		obj.pop();
	}
	return result;
}
std::string spaceremover(std::string& eq) {   
	for (int i = 0; i < eq.length(); i++) {
		if (eq[i] == ' ') {
			eq.erase(i, 1);    // i am removing teh index at which the space exixts and it auto reduces the size to the new string 
			i--;     
		}
	}
	return eq;
}


int main(int argc, char* ar[]) {

	bool flag = false;
	try {
std::string equation = "";
if (argc > 1) {
	for (int i = 1; i < argc; i++) {

		equation += ar[i];
	}
}
else { 
	
	std::cout << "enter expression without commas " << std::endl; // incase user doesnot enter expression 
	getline(std::cin, equation);
	flag = true;
}
		std::string finalExpressionOfPostfix;

		
			if (argc == 2 || flag) { // fpr commas input as "100+2" as it is treated as a whole string 

				equation = spaceremover(equation);  // for the part if user insert "100 + 2" spaces and it will remove spaces
				if (chkvalidation(equation)) {
					finalExpressionOfPostfix = infixToPostFix(equation);
				}
			}
			else if(chkvalidation(equation)) {  // ITS THE BONUS PART IN WHICH USER MAY ENTER IN SPACE 
	          finalExpressionOfPostfix = infixToPostfix(ar, argc);
			}
			std::cout << "Final postfix expression: " << finalExpressionOfPostfix << std::endl;
		double	result = calculator(finalExpressionOfPostfix);
			std::cout << result << std::endl;

			// bonus part : managing memory 
			
				std::cout << " enter  \n M+ : for adding previous  \n MS : for storing in memory \n MR : for reading from memory \n or to press any other character and not to perform any operation "<<std::endl;
				std::string exp;
				std::cin >> exp;
				if (exp == "M+") {
					std::cout << "result after adding result into previous result  is :  " << addToMemory(result) << std::endl;
				}
				else if (exp == "MS") {
					storeResult(result);
					std::cout << "results have been stored " << std::endl;
				}
				else if (exp == "MR") {
					std::cout << " results stored in memory are : " << showPreviousResult() << std::endl;
				}
				else
					return 0;
			

		}catch (const char* msg) {
		std::cout << msg << std::endl;
	}
	
	return 0;
}
