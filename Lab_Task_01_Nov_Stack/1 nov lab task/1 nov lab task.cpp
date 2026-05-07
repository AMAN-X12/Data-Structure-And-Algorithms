// lab task 1 nov.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "stack.h"


int main()
{

	cs::stack obj, obj1,obj2,obj3;
	obj.push(2);
	obj1.push(3);
		obj2.push(4);
	obj3.push(5);
	
	try {
		
		std::cout << " top elemst is :" << obj.TOP()<< std::endl;
	}
	catch (const char* arr) {
		std::cout << "stack has no value" << std::endl;
		std::cout << arr << std::endl;

	}
	if((obj >= obj1))
	std::cout << "stack  1 is  equal or greater " <<   std::endl;
	else 
		std::cout << "stack 2  is  lesser " << std::endl;

	if ((obj != obj1))
		std::cout << "stacks are not  equal " << std::endl;
	else
		std::cout << "stacks are   equal " << std::endl;


	// checking swapping 
	swap(obj2, obj3);
	try {

		std::cout << " top elemst of obj 2 is :" << obj2.TOP() << std::endl;
	}
	catch (const char* arr) {
		std::cout << "stack has no value" << std::endl;
		std::cout << arr << std::endl;

	}
	try {

		std::cout << " top elemst of obj3 is :" << obj3.TOP() << std::endl;
	}
	catch (const char* arr) {
		std::cout << "stack has no value" << std::endl;
		std::cout << arr << std::endl;

	}
	try {
		obj1.pop();


	}
	catch (const char* arr) {
		std::cout << "cant remove element as theres no element " << std::endl;
		std::cout << arr << std::endl;

	}
	return 0;
}