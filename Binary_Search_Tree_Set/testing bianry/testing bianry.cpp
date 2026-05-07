// binaryTree.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include"set.h"
int main()
{

	set<int>obj;
	obj.insert(50);
	obj.insert(40);
	obj.insert(20);
	obj.insert(30);
	obj.insert(35);
	obj.insert(25);
	obj.insert(60);
	obj.insert(80);
	obj.insert(70);
	obj.insert(65);
	obj.insert(79);
	auto it = obj.begin();
	while (it != obj.end()) {
		std::cout << *it << std::endl;
		++it;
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
