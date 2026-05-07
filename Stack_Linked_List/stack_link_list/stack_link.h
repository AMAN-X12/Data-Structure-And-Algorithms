#pragma once
template<typename T>
struct node {
	T val;
	node<T>* next;
};
template<typename T>
class stack_list
{
private:
	node<T>* top;
	int n;
	template<typename N>
	friend bool operator==(const stack_list<N>& obj1, const stack_list<N>& obj2);
	template<typename N>
	friend bool operator!=(const stack_list<N>& obj1, const stack_list<N>& obj2);
	template<typename N>
	friend bool operator<(const stack_list<N>& obj1, const stack_list<N>& obj2);
	template<typename N>
	friend bool operator>(const stack_list<N>& obj1, const stack_list<N>& obj2);
	template<typename N>
	friend bool operator<=(const stack_list<N>& obj1, const stack_list<N>& obj2);
	template<typename N>
	friend bool operator>=(const stack_list<N>& obj1, const stack_list<N>& obj2);
public:
	stack_list() {
		this->top = nullptr;
		this->n = 0;

	}
	~stack_list() {
		while (this->top != nullptr) {
			node<T>* temp;
			temp = this->top;
			this->top = this->top->next;
			delete temp;
		}
	}
	void make_clear() {
		while (this->top != nullptr) {
			node<T>* temp;
			temp = this->top;
			this->top = this->top->next;
			delete temp;
		}
	}
	stack_list(const stack_list<T>& rhs) {
		this->top = nullptr;
		operator =(rhs);
	}
	void operator=(const stack_list<T>& rhs) {
		if (this == &rhs) {
			return;
		}
		make_clear();
		if (rhs.top != nullptr) {
			this->top = new node<T>;
			this->top->val = rhs.top->val;
			node<T>* current;
			node<T>* rhscurrent->next;

			current = this->top;
			rhscurrent = rhs.top;
			while (rhscurrent != nullptr){
				current->next = new node<T>;
				current = current->next;
				current->val = rhscurrent->val;
				rhscurrent = rhscurrent->next;

			}
			current->next = nullptr;

		}
		else {
			this->top = nullptr;

		}
		this->n = rhs->n;
	}
	void push( const T& val) {
		this->n++;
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
	void pop() {

		if (this->top == nullptr)
			throw("stack underflow");

		node<T>* temp;

		temp = this->top;
		this->top = this->top->next;
		delete temp;
		--this->n;
	}
	T TOP() const {
		if (this->top == nullptr)
			throw ("stack underflow");
		return this->top->val;
	}
	bool empty() {
		return (this->top == nullptr);

	}
	int size()const {
		return this->n;
	}

	void remove_specific_node(const T& value) {
		if (this->top == nullptr)
			throw("cant remove  node ");
		// handling for teh forst one 
		if (this->top->val == value) {
			node<T>* temp;
			temp = this->top;
			this->top = this->top->next;
			delete temp;
			temp = nullptr;
			return;
		}
		node<T>* ltop;
		ltop = this->top;
		
		while (ltop ->next!= nullptr) {
			
			
				if (ltop->next->val == value) {
					node<T>* temp;
					temp = ltop->next;
					ltop->next = ltop->next->next;
					delete temp;
					temp = nullptr;
					return;
				
			}
			ltop = ltop->next;
}
	}
	void add_node( const int value, const int putval) {  // value is the value in link list after which you want to put the node
		if (this->top == nullptr)
			throw("cant add node ");

		node<T>* ltop;
		ltop = this->top;
		
		while (ltop != nullptr) {
			if (ltop->val == value) {
				node<T>* temp;
				temp = new node<T>;
				temp->val = putval;
				temp->next = ltop->next;
				ltop->next = temp;
				return;
			}
		
			ltop = ltop->next;
		}
	
	}
	void reverse() {
		node<T >* prev;
		node<T >* current ;
		node<T >* next ;
		prev = nullptr;
		next = nullptr;
		current = this->top;
		while (current != nullptr) {
			next = current->next;
			current->next = prev;
			
			prev = current;
			current = next;
		}
		// moving top
		this->top = prev;
	}

};
template<typename U>
bool operator == (const stack_list<U>& obj1, const stack_list<U>& obj2) {
	if (obj1.n != obj2.n)
		return false; 
	node<U>*ltop;
	node<U>*rtop;   //  move krne k lie 
	ltop = obj1.top;
	rtop = obj2.top;
	/*while (ltop != nullptr && rtop != nullptr) {
		if (ltop->val != rtop->val) {
			return false;
		}
		ltop = ltop->next;
		rtop = rtop->next;

	}
	return ltop==nullptr && rtop==nullptr;*/

	while (ltop != nullptr) {// sizes are same 
		if (ltop->val != rtop->val) {
			return false;
		}
		ltop = ltop->next;
		rtop = rtop->next;
	}
	return  true;
}
template<typename N>
 bool operator!=(const stack_list<N>& obj1, const stack_list<N>& obj2) {
	 return !(obj1 = obj2);

}
 template<typename N>
 bool operator<(const stack_list<N>& obj1, const stack_list<N>& obj2) {
	 if (obj1.n < obj2.n)
		 return true;
	 if (obj2.n > obj1.n)
		 return false;

	 node<N>* ltop;
	 node<N>* rtop;   //  move krne k lie 
	 ltop = obj1.top;
	 rtop = obj2.top;
	 while (ltop != nullptr) {
		
		 if (ltop->val > rtop->val) {
			 return false;
		 }
		 else if (ltop->val < rtop->val)
			 return true;
			 ltop = ltop->next;
			 rtop = rtop->next;

	 }
	 return false ; // both are equal 
 }
template <typename N>
 bool operator>(const stack_list<N>& obj1, const stack_list<N>& obj2) {
	 if (obj1.n > obj2.n)
		 return true;
	 if (obj2.n < obj1.n)
		 return false;

	 node<N>* ltop;
	 node<N>* rtop;   //  move krne k lie 
	 ltop = obj1.top;
	 rtop = obj2.top;
	 while (ltop != nullptr) {

		 if (ltop->val < rtop->val) {
			 return false;
		 }
		 else if (ltop->val > rtop->val)
			 return true;
		 ltop = ltop->next;
		 rtop = rtop->next;

	 }
	 return false; // both are equal 
 }
 template<typename N>
  bool operator<=(const stack_list<N>& obj1, const stack_list<N>& obj2) {
	  return (obj1 == obj2 || obj1 < obj2);
 }
 template<typename N>
  bool operator>=(const stack_list<N>& obj1, const stack_list<N>& obj2) {
	  return (obj1 == obj2 || obj1 > obj2);
 }

