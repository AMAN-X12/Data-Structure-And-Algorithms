#pragma once
#pragma once
#include"node.h"
template <typename K,typename T>
class map
{
private:
	node<K,T>* head;
	int n;
	node<K,T>* successor(node<K,T>* ptr) {
		ptr = ptr->right;
		while (ptr->left != this->head) {
			ptr = ptr->left;
		}
		return ptr;
	}
public:
	map() {
		this->head = new node<K,T>;
		this->head->is_h = true;
		this->head->left = this->head;
		this->head->parent = this->head;
		this->head->right = this->head;
		this->n = 0;

	} // destructor
	~map() {
		if (this->n != 0) {
			this->clear();
		}
		delete this->head; // for cleaning teh overall memory of teh dummy node 
	}
	//size func
	int size()const {
		return this->n;
	}
	// emptyfunc
	bool empty() {
		return (this->n == 0);
	}
	  // clear func
	void clear() {    // by recursion 
		// but it is non recusion func as we cant access anty pointer from main direct
		clearHelper(this->head->parent);
		this->head->parent = this->head; 
		this->head->left = this->head;  
		this->head->right = this->head; 
	}

	// Helper function for recursive deleting teh node
	void clearHelper(node<K,T>* Node) {
		if (Node != this->head) { 
			clearHelper(Node->left);  
			clearHelper(Node->right);  
			delete Node;               
			--this->n;
		}
	}
	//  copy constructor 
	map(const map<K,T>& other) {
		this->operator=(other); //calling teh = operator 
	}
	// assignment = operator
	void operator= (map<K,T>& other) {
		if (this == &other) {
			return; // for teh part when we are self copying
		}
		if (other.n == 0) {
			// means the otehr is empty 
			return;
		}
		this->clear();
		// now we are dealing with the poointers of node for the tree to deal with copy work 
		node<K,T>* newnode; // we are inserting the root node 
		newnode = new node<K,T>;
		newnode->key.first = other.head->parent->key.first;
		newnode->key.second = other.head->parent->key.second;
		newnode->parent = this->head;
		newnode->left = this->head;
		newnode->right = this->head;
		newnode->right = this->head;
		// setting the parent off the this->head
		this->head->parent = newnode;
	     

		node<K,T>* lhs = newnode;
		node<K,T>* rhs = other.head->parent;
		// now copying teh remaning nodes
		while(rhs!=other.head) {
			if (rhs->left != other.head && lhs->left == this->head) { // copying the left part 
				lhs->left = new node<K,T>;
				lhs->left->key.first= rhs->left->key.first;
				lhs->left->key.second= rhs->left->key.second;
				lhs->left->left = this->head;
				lhs->left->right = this->head;
				lhs->left->parent = lhs;
				rhs = rhs->left;
			}
			else if (rhs->right != other.head && lhs->right == this->head){
				lhs->right = new node<K,T>;
				lhs->right->key.first = rhs->right->key.first;
				lhs->right->key.second = rhs->right->key.second;
				lhs->right->left = this->head;
				lhs->right->right = this->head;
				lhs->right->parent = lhs;
				rhs = rhs->right;
			}
			else {
				lhs = lhs->parent; // moving back to parent as if no leaf nodes are present to copy 
				rhs = rhs->parent;
			}
		}
		this->n = other.n;
		// now inserting teh smallest and largest values on the lft and right side of head
		this->head->left = this->head->parent;  // Smallest node
		while (this->head->left->left != this->head) {
			this->head->left = this->head->left->left;
		}
		this->head->right = this->head->parent; // Largest node
		while (this->head->right->right != this->head) {
			this->head->right = this->head->right->right;
		}
	}
	
	void insert(const std::pair<K,T>&  key) {


		// case when teh node is inserted at teh root node 
		if (this->head->parent == this->head) {
			// creating teh new node 
			node<K,T>* nn;
			nn = new node<K,T>;
			nn->key = key;
			nn->left = this->head;
			nn->right = this->head;

			nn->parent = this->head;
			this->head->parent = nn;
			this->head->left = nn;
			this->head->right = nn;
			++this->n;
		}
		else {
			// creating teh new node 
			node<K,T>* nn;
			nn = new node<K,T>;
			nn->key = key;
			nn->left = this->head;
			nn->right = this->head;

			node<K,T>* temp;
			temp = this->head->parent;// gets the address of the root node
			while (true) {
				if (key.first < temp->key.first) {
					if (temp->left == this->head) {
						temp->left = nn;
						nn->parent = temp;
						++this->n;
						if (temp == this->head->left) { //updating the smallest val 
							this->head->left = nn;
						}
						break;
					}
					temp = temp->left;
				}
				else if (key.first > temp->key.first) {
					if (temp->right == this->head) {
						nn->parent = temp;
						temp->right = nn;
						++this->n;
						if (temp == this->head->right) { //updating the largest val 
							this->head->right = nn;
						}
						break;
					}
					temp = temp->right;
				}
				else { 
					// already exists //replacing val
					temp->key.second = key.second;
					delete nn; // at thos point the key already exists
					return;
				}
			}
		}
	}
	class reverse_iterator {
	private:
		node<K, T>* ptr;
		friend class map;
	public:
		reverse_iterator() {
			this->ptr = nullptr;
			
		}
		bool operator!=(const reverse_iterator& obj) const {
			return (this->ptr != obj.ptr);
		}

		reverse_iterator operator++() {
			node<K, T>* temp;
			temp = this->ptr;
			if (temp->left->is_h == false) { 
				temp = temp->left;
				while (temp->right->is_h != true) {
					temp = temp->right;
				}
				this->ptr = temp;
			}
			else {
				node<K, T>* parent;
				parent = temp->parent;
				while (parent->is_h == false && temp == parent->left) {
					temp = parent;
					parent = temp->parent;

				}
				this->ptr = parent;
			}
			return *this;
		}
		std::pair<K, T> operator*() {
			if (this->ptr == nullptr) {
				throw("nullptr here");
			}
			return this->ptr->key;
		}
	};
	reverse_iterator rbegin() {
		reverse_iterator temp;
		temp.ptr = this->head->right;// largest val 
		return temp;
	}
	reverse_iterator rend() {
		reverse_iterator temp;
		temp.ptr = this->head;
		return temp;
	}
	class iterator {
	private:
		node<K,T>* ptr;
		friend class map;
	public:
		iterator() {
			this->ptr = nullptr;
		}
		bool operator!=(const iterator& obj) const {
			return (this->ptr != obj.ptr);
		}
	
		iterator operator++() {
			node<K,T>* temp;
			temp = this->ptr;
			if (temp->right->is_h == false) { // means its right is not the head
				temp = temp->right;
				while (temp->left->is_h != true) {
					temp = temp->left;
				}
				this->ptr = temp;
			}
			else {
				node<K,T>* parent;
				parent = temp->parent;
				while (parent->is_h == false && temp == parent->right) {
					temp = parent;
					parent = temp->parent;

				}
				this->ptr = parent;
			}
			return *this;
		}
		std::pair<K,T> operator*() {
			if (this->ptr == nullptr) {
				throw("nullptr here");
			}
			return this->ptr->key;
		}
	};
	// find func
	iterator find(const K& key) {
		node<K,T>* temp = this->head->parent;
		while (temp != this->head) {
			if (key < temp->key.first) {
				temp = temp->left;
			}
			else if (key > temp->key.first) {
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
	T& operator[](const K& key)  {
		map<K, T> ::iterator it;
		it = this->find(key);
		if (it.ptr == nullptr) {
			// means we have no key
			std::pair<K, T>obj;
			obj.first = key;
			obj.second = T();
			this->insert(obj);
			it = this->find(key);
		}
		return it.ptr->key.second;
	}
	iterator begin() {
		iterator temp;
		temp.ptr = this->head->left;// smallest val 
		return temp;
	}
	int count(const K& key) {
		map<K, T>::iterator it;
		it = this->find(key);
		if (it.ptr == nullptr) {
			return 0;
		}
		else {
			return 1;
		}

	}
	iterator end() {
		iterator temp;
		temp.ptr = this->head;
		return temp;
	}
	// contai n func of map 

	bool contains(const K & key) {
		map<K, T>::iterator it;
		it = this->find(key);
		if (it.ptr == nullptr) {
			return false;
		}
		return true;
	}
	// at func 
	T& at(const K& key) {
		map<K, T> ::iterator it;
		it = this->find(key);
		if (it.ptr != nullptr) {
			return it.ptr->key.second;
		}
		else {
			throw("key does not exists ");
		}
	}
	// erase func
	void erase(const K& key) {
		// we have to deal with three cases
		node<K,T>* temp;
		map<K,T>::iterator it1;
		it1 = this->find(key);
		temp = it1.ptr;
		if (temp == nullptr) {
			throw ("value doesnot exists to delete ");
		}
		node<K,T>* parent;
		parent = temp->parent;
		// case 1 when we have to delete the leaf node 
		if (temp->left == this->head && temp->right == this->head) {
			if (temp == parent->left) {
				parent->left = this->head;
			}
			else if (temp == parent->right) {
				parent->right = this->head;
			}
			delete temp;
			-this->n;
			node<K,T>* l = this->head->parent;  // Smallest node
			while (l->left != this->head) {
				l = l->left;
			}
			node<K,T>* r = this->head->parent; // Largest node
			while (r->right != this->head) {
				r = r->right;
			}
			this->head->left = l;
			this->head->right = r;
			return;
		}

		// now dealing with case 2 
		// when we have to delete a node with only one child 
		// case 2 A:
		 // when the node has only left child
		if (temp->right == this->head) {
			if (temp == parent->left) {
				parent->left = temp->left;
			}
			else if (temp == parent->right) {
				parent->right = temp->left;
			}
			temp->left->parent = parent;
			--this->n;
			delete temp;
			node<K,T>* l = this->head->parent;  // Smallest node
			while (l->left != this->head) {
				l = l->left;
			}
			node<K,T>* r = this->head->parent; // Largest node
			while (r->right != this->head) {
				r = r->right;
			}
			this->head->left = l;
			this->head->right = r;
			return;
		}
		// case 2 B: 
		// when the node has only one right child
		if (temp->left == this->head) {
			if (temp == parent->left) {
				parent->left = temp->right;
			}
			else if (temp == parent->right) {
				parent->right = temp->right;
			}
			if (temp == this->head->parent)
				this->head->parent = temp->right;
			temp->right->parent = parent;
			--this->n;
			delete temp;
			node<K,T>* l = this->head->parent;  // Smallest node adjustment
			
			while (l->left != this->head) {
				l = l->left;
			}
			node<K,T>* r = this->head->parent; // Largest node adjustment
			while (r->right != this->head) {
				r = r->right;
			}
			this->head->left = l;
			this->head->right = r;
			return;
		}
		//case 3:
		// now dealing the case of  deleting node with two childrens
		node<K,T>* successor;
		successor = this->successor(temp);
		node<K,T>* parent_succ;
		parent_succ = successor->parent;
		temp->key.first = successor->key.first;
		temp->key.second = successor->key.second;
		if (temp == this->head->parent) {
			// case if we are deleting the root node 
			this->head->parent = temp;
		}
		if (successor->right != this->head) {
			if (successor == parent_succ->left) {
				parent_succ->left = successor->right;
			}
			else {
				parent_succ->right = successor->right;
			}
			successor->right->parent = parent_succ;
		}
		else { //means it is the leaf node and have no child 
			if (successor == parent_succ->left) {
				parent_succ->left = this->head;
			}
			else if (successor == parent_succ->right) {
				parent_succ->right = this->head;
			}
		}
		--this->n;
		delete successor;

		// now updating again the smallest and the largets node as if we intentionally deleted the one 
		node<K,T>* l = this->head->parent;  // Smallest node
		while (l->left != this->head) {
			l = l->left;
		}
		node<K,T>* r = this->head->parent; // Largest node
		while (r->right != this->head) {
			r = r->right;
		}
		this->head->left = l;
		this->head->right = r;

	}

};

