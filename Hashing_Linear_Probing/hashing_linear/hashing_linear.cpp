// hashing_linear.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
const int FREE = -1;
const int DEL = -1;
template<typename T> 
int hash(const T& val, const T& m) {
    return (val % m);
}
template<typename T> 
class hash_linear {
private: 
    T* table;
    int m; 
public:
    hash_linear(int s = 14) {
        this->m = s;
        this->table = new T[m];
        const  int free = -1;
        for (int i = 0;i < m;i++) {
            table[i] = free;
        }
    }
    ~hash_linear() {
        delete[] this->table;
    }
    void insert(const T& val) {
        int index;
        int h = hash(val, m);
        for (int i = 0; i < m;i++) {
            index = (h + i) % m;    // it is called teh probing // prob sequence (teh value of i) 
            // here the proseq is < 0, 1,2,....,n-1>
            if (table[index] == FREE || table[index] == DEL) {
                table[index] = val;
                ++this->m;
                return;
            }
           
        }
        throw("deos not have any space");
    }
    bool find(const T& val) {
        int index;
        int h;
        h = hash(val, this->m);
        for (int i = 0;i < this->m;i++) {
            index = (h + i) % m;
            if (table[index] != FREE) {
                if (table[index] == val) {
                    return true;
                }
            }
            else {
                return false;
            }
        }
        return false;
    }
    bool erase(const T & val) {
        int index;
        int h; 
        h = hash(val,this->m);
        for (int i = 0;i <this->m;i++) {
            index = (h + i) % m;
            if (table[index] == val) {
                table[index] = DEL;
                --this->m;
                return true;
            }
            if (table[index] == FREE) {
                return false;
            }
         }
        return false;
    }
};
int main()
{
    try {


    }
    catch (const char* msg) {
        std::cout << msg << std::endl;
}
    
}
