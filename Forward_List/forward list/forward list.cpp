// forward list.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include < forward_list >


int main()
{
    std::forward_list<int>l1;
    
    l1.push_front(12);
    l1.push_front(13);
    l1.push_front(14);
  

    auto it = l1.begin();
    while (it != l1.end())
    {
        std::cout << *it << std::endl;
        ++it;
    }
    std::cout << std::endl;
    l1.resize(5,7);
    std::cout << l1.front() << std::endl;
    l1.resize(1, 7);
    std::cout << l1.front() << std::endl;
 /*it = l1.begin();
    while (it != l1.end())
    {
        std::cout << *it << std::endl;
        ++it;
    }
    std::cout << std::endl;
    l1.resize(2, 7);
    it = l1.begin();while (it != l1.end())
    {
        std::cout << *it << std::endl;
        ++it;
    }
    std::cout << std::endl;*/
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
