// selection sort.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

int main()
{

	const int N = 5;
	int arr[N];
	 std:: cout << " enter value s for the array " << std:: endl;
	 for (int i = 0; i < N; i++) {
		 std:: cin >> arr[i];

	 }
	 // selection sorting
	 for ( int i=0 ; i< N-1 ; i++){
		 int min = i;
		 for (int j = i + 1;j < N;j++) {
			 if (arr[j] < arr[min]){
				 min = j;
		 }
		 }
			 if (arr[i] > arr[min]) {
				 int temp = arr[i];
				 arr[i] = arr[min];
				 arr[min] = temp;
			 }

		
	 }

	 for (int i = 0;i < N;i++) {
		  std::cout << arr[i] << " ";

	 }
	 std:: cout << std::endl;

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
