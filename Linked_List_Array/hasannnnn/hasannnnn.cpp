#include <iostream>
using namespace std;

class node {
private:
    int info;
    node* link;
    friend class LLArr;

public:
    node(int x) {
        this->info = x;
        this->link = nullptr;
    }
};

class LLArr {
private:
    node* first;
    node* last;
    int size;

public:
        LLArr() {
        first = nullptr;
        last = nullptr;
        size = 0;
    }

    ~LLArr() {
        while (!empty()) {
            pop();
        }
    }
    LLArr& operator=(const LLArr& other) {
        if (this != &other) {
            // Clear current list
            while (!empty()) {
                pop();
            }

            // Copy from other
            node* temp = other.first;
            while (temp) {
                push(temp->info);
                temp = temp->link;
            }
        }
        return *this;
    }

    void push(int x) {
        node* newNode = new node(x);
        if (first == nullptr) {
            first = last = newNode;
        }
        else {
            last->link = newNode;
            last = newNode;
        }
        size+=1;
    }

    void pop() {
        if (first == nullptr) {
            cout << "List is already empty.\n";
            return;
        }

        node* temp = first;
        first = first->link;
        delete temp;
        --size;

        if (first == nullptr) {
            last = nullptr; // list became empty
        }
    }

    
    bool empty() const {
        return first == nullptr;
    }

    
    int getSize() const {
        return size;
    }

    // Print all elements
    void display() const {
        node* temp = first;
        while (temp != nullptr) {
            cout << temp->info << "\t\t";
            temp = temp->link;
        }
        cout << "NULL\n";
    }
};

int main() {
    LLArr list;
    list.push(10);
    list.push(30);

    cout << "List contents: ";
    list.display();

    list.pop();
    cout << "After popping: ";
    list.display();

    cout << "List size: " << list.getSize() << endl;
    cout << "Is list empty? " << (list.empty() ? "Yes" : "No") << endl;

    return 0;
}
