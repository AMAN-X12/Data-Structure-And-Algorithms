// heap_sort.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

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

template <typename T>
void display() {
	for (int i = 0;i < n;i++) {
		std::cout << data[i] << ":";
	}
	std::cout << endl;
}
template <typename T>
void heapsort() {
	for (int i = (n / 2) - 1; i >= 0; --i) { // heapify 
		reheapdown(data, i, n - 1);
	}
		// now sorting 
	for (int i = n - 1;i > 0;--i) {
		std::swap(data[0], data[i]);
		reheapdowm(data, 0, i - 1);
	}
}
int main()
{
  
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
