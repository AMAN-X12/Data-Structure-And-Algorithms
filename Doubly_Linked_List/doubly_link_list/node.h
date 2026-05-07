#pragma once
template<typename T>
class node {
public:
	T data;
	node<T>* next;
	node<T>* prev;

	void display() {
		std::cout << data << std::endl;
	}
};