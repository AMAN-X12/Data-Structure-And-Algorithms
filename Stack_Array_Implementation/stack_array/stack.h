#pragma once

template<typename T>

class stack
{
private:
	T * data;
	int size;  // for size
	int top;   // tells if satck is available or not 
	template <typename T >
		friend bool operator==(const stack<T>& obj1, const stack<T>obj2);
		template <typename T >
		friend bool operator!=(const stack<T>& obj1, const stack<T>obj2);
		template <typename T >
		friend bool operator<=(const stack<T>& obj1, const stack<T>obj2);
		template <typename T >
		friend bool operator>=(const stack<T>& obj1, const stack<T>obj2);
		template <typename T >
		friend bool operator<(const stack<T>& obj1, const stack<T>obj2);
	template <typename T >
		friend bool operator>(const stack<T>& obj1, const stack<T>obj2);
public:
	stack(const int n=0 ) {
		this->size = n;
		data = new T[this->size];
		top = -1;           // means stack is empty 

	}
	~stack() {
		if (size>0)
			delete[] data;
	}
	int Size()const {         // number of elementsin the array  
		return this->top + 1;
	}
	bool empty() {
		return this->top == -1;
	}
	void push( const T& val) {
		if (this->top<=this->size) {
			++this->top;
			this->data[this->top] = val;
		}

	}
	void pop() {
		if(this->top>=0)
		--this->top;
	else throw("exception underflow");
	}
	T Top() const  {
		if (this->top >= 0)
			return this->data[this->top];
	}
	void operator = (const stack<T>& obj) {
		this->top = obj.top;
		this->size = obj.size;
		if (this->data != nullptr)
		delete[] this->data;
		this->data = new T[this->size];
		if (obj.size > 0)
		{
			for (int i = 0;i < obj.size;i++) {
				this->data[i] = obj.data[i];
			}
		}
	}
	stack(const stack<T>& obj) {
		this->data = nullptr;
		operator=(obj);
	}
};
//non _member functions 
template <typename T >
 bool operator==(const stack<T>& obj, const stack<T>obj1) {
	 if (obj.top != obj1.top) {
		 return false;
	 }
	 for (int i = 0;i < obj.size;i++) {
		 if (obj.data[i] != obj1.data[i])
			 return false;
		 

	 }
	 return true;
}

template <typename T >
 bool operator!=(const stack<T>& obj, const stack<T>obj1) {
	 return !(obj == obj1);

}
 template <typename T >
 bool operator<(const stack<T>& obj, const stack<T>obj1) {
	 if (obj.top < obj1.top) {
		 return true;
	 }
	 if (obj.top > obj1.top)
		 return false;
	 for (int i = 0;i < obj.size;i++) {
		 if (obj.data[i] > obj1.data[i])
			 return false;
		 if (obj.data[i] < obj1.data[i])
			 return true;
	 }
	 return false ; // at this point we have bothh same 
 }
 template<typename T>
 bool operator>(const stack<T>& obj, const stack<T>obj1) {
	 if (obj.top < obj1.top) {
		 return false;
	 }
	 if (obj.top > obj1.top)
		 return true;
	 for (int i = 0;i < obj.size;i++) {
		 if (obj.data[i] > obj1.data[i])
			 return true;
		 if (obj.data[i] < obj1.data[i])
			 return false;
	 }
	 return false; // at this point we have bothh same 
 }

 template<typename T>
 bool operator<=(const stack<T>& obj1, const stack<T>obj2) {
	 return (obj1 < obj2 || obj1 == obj2);
 }
 template<typename T>
 bool operator>=(const stack<T>& obj1, const stack<T>obj2) {
	 return (obj1 > obj2 || obj1 == obj2);
 }