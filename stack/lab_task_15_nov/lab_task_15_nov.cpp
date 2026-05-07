// lab_task_15_nov.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include<stack>
#include<queue>
int main()
{

char name[20];
	std::cout << "enter name " << std::endl;
	std::cin >> name;
	std::stack < char > obj1;
	std::queue<char>obj2;
	for (int i = 0;name[i] != '\0';i++) {
		obj1.push(name[i]);
		obj2.push(name[i]);
	}
	int n1 = obj1.size();
	int n2 = obj2.size();
	bool flag = true;
	for (int i = 0;i < n1;i++) {
		if (obj1.top() == obj2.front()) {
			obj1.pop();
			obj2.pop();
		
		}
		else {
			
			flag = false;
			break;
		}
		
	}
	if (flag) {
		std::cout << "palindrome" << std::endl;
	}
	else {
		std::cout << "not palidrome" << std::endl;
	}
	
	
}
