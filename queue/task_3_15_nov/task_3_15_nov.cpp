// task_3_15_nov.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include"queue.h"
int main()
{
	queue<char>obj(3);
	queue<char>obj1(3);
	queue<char>obj2(3);
	obj.push('a');
	obj.push('b');
	obj.push('c');
	obj1.push('a');
	obj1.push('b');
	obj1.push('c');
	obj2.push('d');
	obj2.push('e');
	obj2.push('f');
	std::cout << " values are equal ? : " << ((obj == obj1) ? "true" : "false") << std::endl;
	std::cout << " obj is  lesser than obj2 ? : " << ((obj < obj2) ? "true" : "false") << std::endl;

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
