#pragma once
#include "tnoed.h"  // Make sure to include your tnode class header file

template <typename K>
class set {
private:
    tnode<K>* head;  // Dummy head node for the tree
    int n;            // Number of nodes

public:
    // Constructor to initialize the set with a dummy head node
    set() {
        this->head = new tnode<K>;
        this->head->parent = this->head;
        this->head->left = this->head;
        this->head->right = this->head;
        this->n = 0;
        this->head->is_head = true;
    }

    // Destructor to clean up the allocated memory
    ~set() {
        delete head;
    }

    // Iterator class to traverse the set
    class iterator {
    private:
        tnode<K>* ptr;
        friend class set;

    public:
        iterator() : ptr(nullptr) {}

        bool operator!=(const iterator& obj) const {
            return (this->ptr != obj.ptr);
        }

        bool operator==(const iterator& other) const {
            return this->ptr == other.ptr;
        }

        K operator*() {
            return this->ptr->key;
        }

        iterator operator++() {
            tnode<K>* ptr = this->ptr;
            if (!ptr->right->is_head) {
                ptr = ptr->right;
                while (!ptr->left->is_head) {
                    ptr = ptr->left;
                }
                this->ptr = ptr;
            }
            else {
                tnode<K>* parent = ptr->parent;
                while (!parent->is_head && ptr == parent->right) {
                    ptr = parent;
                    parent = ptr->parent;
                }
                this->ptr = parent;
            }
            return *this;
        }
    };

    // Returns an iterator pointing to the smallest element (beginning)
    iterator begin() {
        iterator it;
        it.ptr = this->head->left;
        return it;
    }

    // Returns an iterator pointing to the dummy head node (end)
    iterator end() {
        iterator it;
        it.ptr = this->head;
        return it;
    }

    // Inserts a new key into the set
    void insert(const K& key) {
        tnode<K>* nn = new tnode<K>;
        nn->key = key;
        nn->left = this->head;
        nn->right = this->head;

        if (this->head->parent == this->head) { // First node (root)
            nn->parent = nullptr;
            this->head->parent = nn;
            this->head->left = nn;
            this->head->right = nn;
            ++this->n;
            return;
        }

        tnode<K>* temp = this->head->parent;
        bool flag = true;
        while (flag) {
            if (key < temp->key) {
                if (temp->left == this->head) {
                    temp->left = nn;
                    nn->parent = temp;
                    if (temp == this->head->left) {
                        this->head->left = nn; // Update smallest node
                    }
                    flag = false;
                }
                temp = temp->left;
            }
            else if (key > temp->key) {
                if (temp->right == this->head) {
                    temp->right = nn;
                    nn->parent = temp;
                    if (temp == this->head->right) {
                        this->head->right = nn; // Update largest node
                    }
                    flag = false;
                }
                temp = temp->right;
            }
            else {
                delete nn; // Duplicate keys are not allowed
                return;
            }
        }
        ++this->n;
    }

    // Finds and returns an iterator pointing to the key, if it exists
    iterator find(const K& key) {
        tnode<K>* temp = this->head->parent;
        while (temp != this->head) {
            if (key < temp->key) {
                temp = temp->left;
            }
            else if (key > temp->key) {
                temp = temp->right;
            }
            else {
                iterator it;
                it.ptr = temp;
                return it;
            }
        }
        return iterator(); // Return an empty iterator if not found
    }

    // Erases a key from the set
    void erase(const K& key) {
        iterator pos = find(key);
        tnode<K>* ptr = pos.ptr;

        if (ptr == this->head) {
            return; // Key not found
        }

        tnode<K>* parent = ptr->parent;

        // Case 1: Deleting a leaf node
        if (ptr->left == this->head && ptr->right == this->head) {
            if (ptr == parent->left) {
                parent->left = this->head;
            }
            else {
                parent->right = this->head;
            }
            delete ptr;
            return;
        }

        // Case 2a: Node has only one left child
        if (ptr->right == this->head) {
            if (ptr == parent->left) {
                parent->left = ptr->left;
            }
            else {
                parent->right = ptr->left;
            }
            ptr->left->parent = parent;
            delete ptr;
            return;
        }

        // Case 2b: Node has only one right child
        if (ptr->left == this->head) {
            if (ptr == parent->left) {
                parent->left = ptr->right;
            }
            else {
                parent->right = ptr->right;
            }
            ptr->right->parent = parent;
            delete ptr;
            return;
        }

        // Case 3: Node has two children
        tnode<K>* successor = ptr->right;
        while (successor->left != this->head) {
            successor = successor->left;
        }

        // Replace the node's key with the successor's key
        ptr->key = successor->key;

        // Handle the successor's right child (if it exists)
        tnode<K>* succ_parent = successor->parent;
        if (successor->right != this->head) {
            if (succ_parent->left == successor) {
                succ_parent->left = successor->right;
            }
            else {
                succ_parent->right = successor->right;
            }
           successor->right->parent = succ_parent;
        }
        else {
            // Successor is a leaf node
            if (succ_parent->left == successor) {
                succ_parent->left = this->head;
            }
            else {
                succ_parent->right = this->head;
            }
        }

        delete successor;
    }
};
