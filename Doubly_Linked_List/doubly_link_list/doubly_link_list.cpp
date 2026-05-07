// doubly_link_list.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include"node.h"
#include"list.h"
template <typename T>
void display(list<T>& obj) {
	typename list<T> ::iterator it;
	it = obj.begin();
	while (it != obj.end()) {
		std::cout << (*it) << std::endl;
		++it;
	}
}
template <typename T>
void r_display(list<T>& obj) {
	typename list<T> ::r_iterator it;
	it = obj.rbegin();
	while (it != obj.rend()) {
		std::cout << (*it) << std::endl;
		++it;
	}
}
int main()
{
	list<int>obj;
	list<int>obj1;
	std::cout << (obj.empty() ? "empty" : "not empty") << std::endl;
	obj.push_back(1); 
	obj.push_back(2);
	obj.push_back(3);
	obj.push_front(4);
	obj.push_front(5);

	std::cout << (obj.empty()?"empty":"not empty") << std::endl;
	std::cout << obj.front() << std::endl;
	std::cout << obj.back() << std::endl;
	std::cout << "displaying the list in normal " << std::endl;
	display(obj);
	//std::cout << " size is " << obj.size() << std::endl;
	std::cout << "displaying the list in reverse " << std::endl;
	r_display(obj);
	obj1 = obj;
	std::cout << "displayin the list " << std::endl;
	display(obj1);
	list<int> ::iterator it;
	it = obj.begin();
	++it;
	obj.insert(0,it);
	std::cout << "after inserting at the begining location " << std::endl;
	display(obj);
	obj.pop_back();
	std::cout << "after poping from last " << std::endl;
	display(obj);
	obj.pop_front();
	std::cout << "after poping from front " << std::endl;
	display(obj);
	std::cout << "deleting the number at 2nd node" << std::endl;
	it = obj.begin();
	++it;
	++it;
	obj.erase(it);
	std::cout << "after erasing" << std::endl;
	display(obj);
	std::cout << "resizing to shrink" << std::endl;
	obj1.resize(3);
	display(obj1);
	std::cout << "getting default expanded val" << std::endl;
	obj1.resize(4);
	display(obj1);
	std::cout << "after resizing to expand" << std::endl;
	obj1.resize(5, 6);
	display(obj1);
	std::cout << "merging" << std::endl;
	list<int>obj2;
	list<int>obj3;
	obj2.push_back(1);
	obj2.push_back(3);
	obj2.push_back(5);
	obj3.push_back(2);
	obj3.push_back(4);
	obj3.push_back(6);
	obj2.merge(obj3);
	display(obj2);
	list<int>obj4;
	obj4.push_back(1);
	obj4.push_back(1);
	obj4.push_back(2);
	obj4.push_back(2);
	obj4.push_back(3);
	obj4.push_back(3);
	std::cout << "checking uniqueness " << std::endl;
	int numberremoved = obj4.unique();
	display(obj4);
	std::cout << numberremoved << " numbers are removed" << std::endl;
	return 0;
} 

