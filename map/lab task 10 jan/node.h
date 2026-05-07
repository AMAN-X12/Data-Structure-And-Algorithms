// for converting set to map 
#pragma once
#include<iostream>
template <typename K, typename T >

class node
{
public:
	std::pair<K, T> key;
	node<K,T>* parent;
	node<K,T>* left;
	node<K,T>* right;
	bool is_h;
	node() {
		this->is_h = false;
	}
};

