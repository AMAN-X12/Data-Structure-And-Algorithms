// dsa assignment q 2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <ctime> // gives time for our srand (time(0))
#include <cstdlib>   // standard llibrary for rand() function
#include<chrono>
#include<fstream>



      // alorithms 
void selection_sort_best(int arr[], int s) {
    int min;
    for (int i = 0;i < s-1;i++) {    // at this point we are doing n-1 swappings as we are comparing indexes and if we find asny index we do swap other ise dont do any swap
        min = i;
        for (int j = i+1;j < s;j++) {
            if (arr[min]>arr[j]  )
                min = j;
        }
        if (arr[min]<arr[i]  ) {
            //swaping
            int temp = arr[i];
            arr[i] = arr[min];
            arr[min] = temp;
        }
    }
}
void  selection_sort_wrong(int arr[], int n) {
    int minValue;
    int minIndex;                                         // this agorith is doing n*n  swaps


    for (int i = 0;i < n - 1;i++) {
        minValue = arr[i];
        minIndex = i;
        for (int j = i + 1;j < n;j++) {
            if (minIndex > arr[j]) {
                minValue = arr[j];
                minIndex = j;
                    }
            }
               // swaping 
        arr[minIndex] = arr[i];
        arr[i] = minValue;
            }
}
void bubbleSort(int arr[], int n) {
    bool swep = true;
    for (int i = 1;i < n ;i++) {
        for (int j = 0;j < n - i;j++) {
            if (arr[j] > arr[j + 1]) {
                //swaping
                int temp = arr[j+1];
                arr[j + 1] = arr[j];
                arr[j] = arr[j + 1];
                swep = false;
            }
        }
        if (swep) {                 // swep = true means no swap has done in other words array is already sorted
            return;
        }
    }
}
void insertioNSorting(int  arr[],int size) {
    int sortedPart;
    for (int i = 1;i < size;i++) {
        sortedPart = arr[i];
        int j = i - 1;
        for (;j >=0;j--) {
            if (sortedPart < arr[j]) {
                //swaping values
                arr[j + 1] = arr[j];
            }
            else {
                break;
            }

        } 
   
            arr[j + 1] = sortedPart;
        
    }
}
    // arrayss generating
void genrteAccending_randomly_array(int arr[], int s) {

    int count = 0;
    srand(time(0));
    int num = rand();
   
    // now assemding  sorted values for second array
    while (count < s) {
        num = num + 1;
        arr[count] = num;

        ++count;
    }
}
void ganertedecending_randomly_array(int arr[], int s) {

    int count = 0;
    srand(time(0));
    int num = rand();

    // now assemding  sorted values for second array
    while (count < s) {
        num = num - 1;
        arr[count] = num;

        ++count;
    }
}
void ganertRandomValue(int arr[],int s) {
    srand(time(0));   // we are using it to get random vealues every time the perogra runs y geting time 
    // GENErating values random by using rand() func and seeding it by srand(time(0)) using time 
    for (int i = 0;i < s;i++) {
        arr[i] = rand() % 50 + 2;           // we are using random values ranging from 2 to 51
    }
   }

      // measuring execution time 
double measureTimeForInsertion(int arr1[], int s) {
   
        auto s1 = std::chrono::high_resolution_clock::now();
        insertioNSorting(arr1, s);
        auto s2 = std::chrono::high_resolution_clock::now();
        auto  lasts = std::chrono::duration_cast<std::chrono::microseconds>(s2 - s1).count();
      
    return lasts;

}
double measureTimeForSelectionBest(int arr1[], int s) {
    
    auto s1 = std::chrono::high_resolution_clock::now();
    selection_sort_best(arr1, s);
    auto s2 = std::chrono::high_resolution_clock::now();
    auto  lasts = std::chrono::duration_cast<std::chrono::microseconds>(s2 - s1).count();
       return lasts;
}
double measureTimeForSelectionworst(int arr1[], int s) {
    auto s1 = std::chrono::high_resolution_clock::now();
    selection_sort_wrong(arr1, s);
    auto s2 = std::chrono::high_resolution_clock::now();
    auto  lasts = std::chrono::duration_cast<std::chrono::microseconds>(s2 - s1).count();
       return  lasts;
}
double measureTimebubble(int arr1[], int s) {
    auto s1 = std::chrono::high_resolution_clock::now();
    bubbleSort(arr1, s);
    auto s2 = std::chrono::high_resolution_clock::now();
    auto  lasts = std::chrono::duration_cast<std::chrono::microseconds>(s2 - s1).count();
    return lasts;
}
void display(int arr[],int s) {
    for (int i = 0;i < s;i++)
        std::cout << arr[i] << " ";
   std::cout << std::endl;
   std::cout << " -----------------" << std::endl;
}

int main ()
{
    // opening csv file 
    std::ofstream fileas;
    fileas.open("resultFile.csv");
    if (!fileas.is_open()) {
        std::cout << "file not opened" << std::endl;
        return 1;
    }
    fileas << " algorithm ,arraySize ,ArrayTypr ,AverageTime(microsec) \n" << std::endl;

   const int SIZE = 50;
    int arrB[SIZE];  // assending 
    int arrC[SIZE];  // dcending 
    int arrA[SIZE];   // random

  
        // for insertion sorting 
 
    double sum1 = 0, sum2 = 0, sum3 = 0;
    double avg1 = 0, avg2 = 0, avg3 = 0;

    for (int i = 0;i < 10;i++) {               // DOING 10 ITERATIONS
        genrteAccending_randomly_array(arrB, SIZE);
        display(arrB, SIZE);
        ganertedecending_randomly_array(arrC, SIZE);
        display(arrC, SIZE);
        ganertRandomValue(arrA, SIZE);
        display(arrA, SIZE);
        sum1 = sum1 + measureTimeForInsertion(arrA, SIZE);    // for randomly array
        sum2 = sum2 + measureTimeForInsertion(arrB, SIZE);    //for accending array 
        sum3 = sum3 + measureTimeForInsertion(arrC, SIZE);    //for decending array
    }
    avg1 = sum1 / SIZE;
    avg2 = sum2 / SIZE;
    avg3 = sum3 / SIZE;

    fileas << "Insertion ," << SIZE << " ,random ," << avg1 << std::endl;
    fileas << "Insertion ," << SIZE << " ,Accending ," << avg2 << std::endl;
    fileas << "Insertion ," << SIZE << " ,Decending ," << avg3 << std::endl;




        // for selection sroting best part in which n-1  swaps are perfomed
         
        sum1 = 0, sum2 = 0, sum3 = 0;
        avg1 = 0, avg2 = 0, avg3 = 0;

        for (int i = 0;i < 10;i++) {
            genrteAccending_randomly_array(arrB, SIZE);
            display(arrB, SIZE);
            ganertedecending_randomly_array(arrC, SIZE);
            display(arrC, SIZE);
            ganertRandomValue(arrA, SIZE);
            display(arrA, SIZE);
            sum1=sum1+ measureTimeForSelectionBest(arrA, SIZE);    // for randomly array
            sum2=sum2+ measureTimeForSelectionBest(arrB, SIZE);    //for accending array 
            sum3=sum3+ measureTimeForSelectionBest(arrC, SIZE);    //for decending array
        }
        avg1 = sum1 / SIZE;
        avg2 = sum2 / SIZE;
        avg3 = sum3 / SIZE;

        fileas << "sortingBest ," << SIZE << ",random ," << avg1 << std::endl;
        fileas << "sortingBest ," << SIZE << ",Accending ," << avg2 << std::endl;
        fileas << "sortingBest ," << SIZE << ",Decending ," << avg3 << std::endl;

        // for selection sroting worst part in which n*n  swaps are perfomed

        sum1 = 0, sum2 = 0, sum3 = 0;
        avg1 = 0, avg2 = 0, avg3 = 0;

        for (int i = 0;i < 10;i++) {
            genrteAccending_randomly_array(arrB, SIZE);
            display(arrB, SIZE);
            ganertedecending_randomly_array(arrC, SIZE);
            display(arrC, SIZE);
            ganertRandomValue(arrA, SIZE);
            display(arrA, SIZE);
            sum1 = sum1 + measureTimeForSelectionworst(arrA, SIZE);    // for randomly array
            sum2 = sum2 + measureTimeForSelectionworst(arrB, SIZE);    //for accending array 
            sum3 = sum3 + measureTimeForSelectionworst(arrC, SIZE);    //for decending array
        }
        avg1 = sum1 / SIZE;
        avg2 = sum2 / SIZE;
        avg3 = sum3 / SIZE;

        fileas << "sortingWorst ," << SIZE << ",random ," << avg1 << std::endl;
        fileas << "sortingWorst ," << SIZE << " ,Accending ," << avg2 << std::endl;
        fileas << "sortingWorst,"<<SIZE<<", Decending, " << avg3 << std::endl;




            // for bubble sort 
            sum1 = 0, sum2 = 0, sum3 = 0;
        avg1 = 0, avg2 = 0, avg3 = 0;

        for (int i = 0;i < 10;i++) {
            genrteAccending_randomly_array(arrB, SIZE);
            display(arrB, SIZE);
            ganertedecending_randomly_array(arrC, SIZE);
            display(arrC, SIZE);
            ganertRandomValue(arrA, SIZE);
            display(arrA, SIZE);
            sum1 = sum1 + measureTimebubble(arrA, SIZE);    // for randomly array
            sum2 = sum2 + measureTimebubble(arrB, SIZE);    //for accending array 
            sum3 = sum3 + measureTimebubble(arrC, SIZE);    //for decending array
        }
        avg1 = sum1 / SIZE;
        avg2 = sum2 / SIZE;
        avg3 = sum3 / SIZE;

        fileas << "BubbleSort ," << SIZE << " ,random ," << avg1 << std::endl;
        fileas << "BubbleSort ," << SIZE << " ,Accending ," << avg2 << std::endl;
        fileas << "BubbleSort ," << SIZE << ",Decending ," << avg3 << std::endl;

        fileas.close();
        return 0;
         }

      
    
    


