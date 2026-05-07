#pragma once
#include<iostream>

template<typename T>
void swap(T& x,T& y) {
	T temp;
	temp = x;
	x = y;
	y = temp;
}
template<typename T>
void reheapdown(T data[], int first, int last) { // for removing the violations
	int left, right, max;
	left = (first * 2) + 1;
	right = (first * 2) + 2;
	// heap me hr node ka paent ho ga 
	max = left; // left is liea assume kia he k agr left nhi ho ga tu right  bi nhi ho ga 
	if (left <= last) {
		// now we have to chk whether ts right child exists or no t
		if (right <= last &&
			data[right] > data[left]) {
			max = right;

		}
		if (data[first] < data[max]) {
			swap(data[first], data[max]);
			reheapdown(data, max, last);
		}
	}

}
template<typename T>
void reheapUp(T data[], int first, int last) { // for removing the violations
	// new node is stored in last 
	int parent;
	parent = (last - 1) / 2;
	if (last > parent) { // us wqt enter kre ge is func me jb dono equal nhi ho ge 
		if (data[last] > data[parent]) {
			swap(data[last], data[parent]);
			reheapUp(data, first, parent);
		}
	}
}
template<typename T>
class  priority_queue{
private:
	T* data;
	int last_index;
	int size;
public:
	priority_queue(int s = 100) {
		size = s;
		last_index = -1;
		data = new T[size];
	}
	~priority_queue() {
		delete[] data;
	}
	void pop() {
		data[0] = data[last_index];
		--last_index;
		reheapdown(data,0, last_index);

	}
	void push(const T& val) {
	this->last_index++;
	this->data[last_index] = val;
	reheapUp(data, 0, last_index);
	 }
	bool empty() const {
		return last_index == -1;
	}
	bool full() const  {
		return this->size - 1 == last_index;
	}
	int  SIZE() const {
		return (last_index+1);
	}
	void make_empty() {
		this->last_index = -1;
	}
	T top() const {
		return data[0];
	}

	
}; 
