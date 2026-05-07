// queue_array.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "queue_array.h"

int main()
{
	
		cs::queue<char>obj(2);
		cs::queue<char>obj1(2);
	
		try {
			obj.push('A');
			obj.push('b');
		
		}
		catch (const char* msg) {
			std::cout << msg <<" not enough memory "<< std::endl;
		}
		/*try {
			obj.pop();
			obj.pop();
			obj.pop();
		}
		catch (const char* msg) {
			std::cout << msg << " above enough memory popping " << std::endl;
		}*/
		
	//	obj1.display();
		obj1.push('a');
		obj1.push('b');
	//	obj1.display();
		
		std::cout <<"equality chk : " << (obj == obj1 ? "true" : "false") << std::endl;
		std::cout << "non_equality chk : " << (obj != obj1 ? "true" : "false") << std::endl;
		std::cout << "greater chk : " << (obj > obj1 ? "true" : "false") << std::endl;
		std::cout << "lesser chk : " << (obj < obj1 ? "true" : "false") << std::endl;
		std::cout << " greater and equality chk : " << (obj >= obj1 ? "true" : "false") << std::endl;
		std::cout << " lesser and equality chk : " << (obj <= obj1 ? "true" : "false") << std::endl;
	
		return 0;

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
