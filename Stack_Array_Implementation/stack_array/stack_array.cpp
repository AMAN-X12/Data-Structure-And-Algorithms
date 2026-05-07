

#include <iostream>
#include "stack.h"

int main()
{
    stack<int>obj(4);
    obj.push(1);
    obj.push(2);
    obj.push(3);
    obj.push(4);
    for (int i = 0;i < 5;i++) {
        std::cout << obj.Top() << " : " << std::endl;
        obj.pop();
    }

}
