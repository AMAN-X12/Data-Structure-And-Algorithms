// lab task 10 jan.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "map.h"

int main()
{
	try {
		map<int, std::string > obj;
		obj.insert({ 1,"ali" });
		obj.insert({ 2,"aman" });
		map<int, std::string>::iterator it = obj.begin();
		while (it != obj.end()) {
			std::cout << (*it).first << " : " << (*it).second << std::endl;
			++it;
		}
		//obj2=obj;

		std::cout << obj.at(2) << std::endl;
		std::cout << (obj.contains(1) ? "present" : "absent") << std::endl;
		std::cout << obj.count(1) << std::endl;
		obj[3] = "ahsan";
		it = obj.begin();
		while (it != obj.end()) {

			std::cout << (*it).first << " : " << (*it).second << std::endl;
			++it;
		}
		std::cout << "testing reverse iterators" << std::endl;
		map<int, std::string>::reverse_iterator it1;
		it1 = obj.rbegin();
		while (it1 != obj.rend()) {
			std::cout << (*it1).first << " : " << (*it1).second << std::endl;
			++it1;
		}

		std::cout << " chcking the erase func" << std::endl;
		obj.erase(1);
		it = obj.begin();
		while (it != obj.end()) {
			std::cout << (*it).first << " : " << (*it).second << std::endl;
			++it;
		}
		
	}
	catch (const char* msg) {
		std::cout << msg << std::endl;
	}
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
