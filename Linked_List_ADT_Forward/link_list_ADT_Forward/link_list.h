#pragma once
#include"node.h"
template<typename T>


class link_list
{

private:
	node<T>* top;
	int n;
public:
	link_list() {
		this->top = nullptr;
		n = 0;
	}
		~link_list() {
			while (this->top != nullptr) {
				node<T> *temp = this->top;
				this->top = this->top->next;
				delete temp;


			}

		}
		void push_begin(const T& val) {
			++this->n;

			node<T>* temp;
			temp = new node<T>;
			if (temp == nullptr)
				throw("stack overflow"); // in case memory in pc is full

			temp->val = val;
			if (this->top == nullptr)
				temp->next = nullptr;
			else
				temp->next = this->top;
			this->top = temp;
		}
	
	void pop_front() {

		if (this->top == nullptr)
			throw("stack underflow");

		node<T>* temp;

		temp = this->top;
		this->top = this->top->next;
		delete temp;
		--this->n;
	}
	T front() const {
		if (this->top == nullptr)
			throw ("stack underflow");
		return this->top->val;
	}
	T size() {
		return this->n;
	}
	


	class iterator {
	private: 
		node<T>* ptr;
		friend  link_list;
		
	public:
		bool operator!= (const iterator & rhs) const  {
			return (this->ptr != rhs.ptr);
		}
		T& operator*   () {
			return this->ptr->val;
	 }
		iterator operator++ () {
			// pre increment operator 
			 this->ptr=this ->ptr->next;
			 return *this;
		}

		iterator operator++(int) {
			iterator temp;
			temp = this->ptr;
			this->ptr = this->ptrr->next;
			return temp;
		}
	};


	iterator begin() {
		iterator tamp;
		tamp.ptr = this->top;
		return tamp;
	}
	iterator end() {
		iterator temp;
		temp.ptr = nullptr;
		return temp;
	}

		 
};

