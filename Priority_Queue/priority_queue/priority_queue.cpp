// priority_queue.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include"priority_queue.h"

int main()
{
    priority_queue<int>q(8);
    q.push(10);
    q.push(5);
    q.push(7);
    q.push(20);
    q.push(6);
    std::cout << q.top() << std::endl;
    q.pop();
    std::cout << q.top() << std::endl;
}

