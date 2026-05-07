// hashing.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "list.h"


template<typename T>
int hash(T k, int m) {
	return(k % m);
}
template<typename T>
class hash_chaning {
private:
	list<T> * table;
	int m;
public:
	hash_chaning(int s = 15) {
		m = s;
		table = new list<T>[m];
	}
	~hash_chaning() {
		delete[] table;
	}
	void insert(const T& val) {
		int index = hash(val, m);
		table[index].push_front(val);
	}
	bool find(const T & val ) const {
		int index = hash(val, m);
		if (table[index].find(val)) {
			return true;
		 }
		return false;
	}
	bool erase(const T& val) {
		int ind = hash(val, m);
		if (find(val)) {
			table[ind].erase(val);
		}
		else
			return false;
	}
};
int main()
{
	hash_chaning<int> t(9);
	t.insert(2);
   
}