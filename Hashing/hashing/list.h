#pragma once
#include"node.h"

template<typename T>
class list {
private:
	node<T>* head;
	int n;
public:
	list() {

		this->head = nullptr;
		this->head = new node<T>; // dummy node
		this->head->next = this->head;
		this->head->prev = this->head;  // at thsi point we have a duum y node both ponting to head 
		this->head->data = T();
		this->n = 0;

	}

	T front() const {  // returns the front element 
		return this->head->next->data;
	}
	T back() const {   // returns the last element
		return this->head->prev->data;
	}
	void push_back(const T& val) {
		node<T>* nn;
		nn = new node<T>;
		nn->data = val;
		nn->prev = this->head->prev;
		nn->next = this->head;
		this->head->prev->next = nn;
		this->head->prev = nn;
		++this->n;
	}

	void push_front(const T& val) {
		node<T>* nn;
		nn = new node<T>;
		nn->data = val;
		nn->prev = this->head;
		nn->next = this->head->next;
		this->head->next->prev = nn;
		this->head->next = nn;
		++this->n;
	}
	bool empty() const {
		return (this->n == 0);
	}
	T size() const {
		return this->n;
	}
	void clear() {
		node < T>* temp;
		temp = this->head->next;
		while (temp != this->head) {
			node<T>* current;
			current = temp;
			temp = temp->next;
			--this->n;
			delete current;
		}
		// now reserting the dummy node pointer 
		this->head->next = this->head;
		this->head->prev = this->head;
	}

	~list() {
		if (this->head) {
			clear();
			delete this->head; //  deleting teh dummy node
			this->head = nullptr;

		}
	}
	list<T>& operator=(const list<T>& rhs) {
		if (this!=&rhs){
		// checking if the rhs list exists or not 
		if (rhs.n > 0) { // means teh rhs list exists 
			this->clear(); // clear teh current list 
			this->head = new node<T>;
			this->head->next = this->head;
			this->head->prev = this->head;
			this->head->data = T();
			this->n = 0;
			// to avoid same pointer issue 
		 list<T> ::iterator it;
			it = rhs.begin();
			while (it != rhs.end()) {
				this->push_back(*it);
				++it;
			}
			return *this;
		}
		}
		std::cout << "rhs lidt does not exists" << std::endl;
	}
	void pop_back() {
		if (this->n == 0) {
			std::cout << "alredy empty" << std::endl;
			return;
		}
		node<T>* temp;
		temp = this->head->prev;
		temp->prev->next = this->head;
		this->head->prev = temp->prev;
		delete temp;
		--this->n;
		}
	
	void pop_front() {
		if (this->n == 0) {
			std::cout << "alredy empty" << std::endl;
			return;
		}
		node<T>* temp;
		temp = this->head->next;
		temp->next->prev = this->head;
		this->head->next = temp->next;
		delete temp;
		--this->n;
	}
	// iterator class
	class iterator  {
	private:
		node<T>* ptr;
		friend list;
	public:
		iterator() {
			ptr = nullptr;
		}
		bool operator!=  (const iterator& obj) const  {
			return (this->ptr != obj.ptr); // compare address
		}
		bool operator==(const iterator& other) const {
			return this->ptr == other.ptr;
		}

		T operator* () const {
			return this->ptr->data;
		}
		iterator operator++ (){
			this->ptr = this->ptr->next;
			return *this;
	}
		iterator operator++ (int) {
			iterator temp;
			temp.ptr = this->ptr;
			this->ptr = this->ptr->next;
			return temp;
		}
		iterator operator--() {
			this->ptr = this->ptr->prev;
			return *this;
		}
		iterator operator-- (int) {
			iterator temp;
			temp.ptr = this->ptr;
			this->ptr = this->ptr->prev;
			return temp;
		}
		~iterator() {
			this->ptr = nullptr;
		}
	 };
	iterator begin()  const {
		iterator temp;
		temp.ptr = this->head->next; // point to first element on front 
		return temp;
	}
	iterator end() const {
		iterator temp;
		temp.ptr = this->head;
		return temp;
	}
	iterator  insert(const T& val, iterator pos) {
		node<T>* temp;
		temp = new node<T>;
		temp->data = val;
		temp->next = pos.ptr;
		temp->prev = pos.ptr->prev;
		pos.ptr->prev->next = temp;
		pos.ptr->prev = temp;
		++this->n;
		iterator it;
		it.ptr = temp;
		return it;
	}
	void erase(iterator pos) {
		if (this->n == 0) {
			std::cout << "lsit is empty" << std::endl;
			return;
		}
		pos.ptr->prev->next = pos.ptr->next;
		pos.ptr->next->prev = pos.ptr->prev;
		delete pos.ptr;
		--this->n;

	}
	void resize(const int& count) {
			while (this->n>count) {
				this->pop_back();
			}
			while (this->n < count) {
				this->push_back(T());
			}
	}
	void resize(const int& count, const int val) {
		while (this->n > count) {
			this->pop_back();
		}
		while (this->n < count) {
			this->push_back(val);
		}
		}
	/*void merge(list<T>& other) { // Assuming both lists are sorted
		if (other.empty()) { // If the 'other' list is empty, nothing to merge
			std::cout << "The other list is empty." << std::endl;
			return;
		}

		iterator it = this->begin(); // Iterator for the current list
		iterator it1 = other.begin(); // Iterator for the 'other' list

		while (it1 != other.end()) { // Traverse the 'other' list
			if (it == this->end() || *it > *it1) {
				// Insert the current node from 'other' before 'it'
				node<T>* newNode = new node<T>;
				newNode->data = *it1;

				// Updating links for the new node
				newNode->prev = it.ptr->prev;
				newNode->next = it.ptr;

				if (it.ptr->prev) { // If 'it' is not the head
					it.ptr->prev->next = newNode;
				}
				it.ptr->prev = newNode;

				if (it == this->begin()) { // If inserting at the start
					this->head->next = newNode;
				}

				// Move to the next node in 'other' and delete the old node
				node<T>* temp = it1.ptr;
				++it1;  
				delete temp;

				++this->n; // Increase size of the current list
				--other.n; // Decrease size of the 'other' list
			}
			else {
				// Move to the next node in the current list
				++it;
			}
		}
		
	
		// Clear the 'other' list head if empty
		if (other.empty()) {
			other.head->next = other.head;
			other.head->prev = other.head;
			std::cout << "Merge operation completed successfully." << std::endl;
		}
	}*/
	void merge(list<T>& other) {
		if (other.empty()) {
			std::cout << " lisy is empty " << std::endl;
			return;

		}
		iterator it = this->begin();
		iterator it1 = other.begin();
		while (it1 != other.end()) {
			if (it == this->end() || *it > *it1) {
				node<T>* newnode;
				newnode = new node<T>;
				newnode->data = *it1;
				newnode->prev = it.ptr->prev;
				newnode->next = it.ptr;
				if (it.ptr->prev!= this->head) { // we can write also (it.ptr->prev)
					it.ptr->prev->next = newnode;
				}
				it.ptr->prev = newnode;
				if (it == this->begin()) {
					this->head->next = newnode;
				}
				// deleting the node from other 
				node<T>* temp;
				temp = it1.ptr;
				++it1;
				delete temp;
				--other.n;
				++this->n;
			}
			else {
				++it;
			}
		}
		if (other.empty()) {
			other.head->next = other.head;
			other.head->prev = other.head;
			std::cout << "operation complete " << std::endl;
		}
	}
	T unique() {
		int count=0; // counts how many words are reduced
		iterator it;
		it = this->begin();
		while (it != this->end()) {
			iterator nextit = it;
			nextit++;
			if (nextit != this->end() && *it == *nextit) {
				node<T>* duplicate;
				duplicate = nextit.ptr;
				nextit.ptr->next->prev = it.ptr;
				it.ptr->next = nextit.ptr->next;
				count++;
				delete duplicate;
			}
			else
				++it;
		}
		return count;
	}

	// reverse iterator class 
	class r_iterator {
	private:
		node<T>* ptr;
		friend class list;
	public:
		r_iterator() {
			this->ptr = nullptr;
		}

		bool operator!=  (const r_iterator& obj) const {
			return (this->ptr != obj.ptr); // compare address
		}
		T operator* () const {
			return this->ptr->data;
		}
		r_iterator operator++ () {
			this->ptr = this->ptr->prev;
			return *this;
		}
		r_iterator operator++ (int) {
			r_iterator temp;
			temp.ptr = this->ptr;
			this->ptr = this->ptr->prev;
			return temp;
		}
		r_iterator operator--() {
			this->ptr = this->ptr->next;
			return *this;
		}
		r_iterator operator-- (int) {
			r_iterator temp;
			temp.ptr = this->ptr;
			this->ptr = this->ptr->next;
			return temp;
		}
		~r_iterator() {
			this->ptr = nullptr;
		}
	};
	r_iterator rbegin()  const {
		r_iterator temp;
		temp.ptr = this->head->prev; // point to last element 
		return temp;
	}
	r_iterator rend() const {
		r_iterator temp;
		temp.ptr = this->head;
		return temp;
	}
};