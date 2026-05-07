#pragma once
# include<iostream>

namespace cs {
	template < typename T> 
	class stack
	{
	private :
		T* data;
		int top; 
		int SIZE;
	public:
		stack ( int s ) {
			this->SIZE = s;
			data = new T[SIZE];
			top = -1;

		}
		~stack() {
			delete[] data;

		}
		void operator = (const stack<T>& rhs) {
			this->top =rhs. top;
			this->SIZE =rhs. SIZE;
			delete[] this->data;
			// allocatting memory 
			if (this->SIZE > 0) {
				this->data = new T [this->SIZE];
				for (int i = 0; i < this->SIZE; i++) {
					this->data[i] = rhs.data[i];
				}
			}
		}
		stack(const stack<T> &rhs) {
			this->data = nullptr;
			operator=(rhs);
		}
		void push(T val ) {
			if (top != this->size - 1) {
				++top;
				this->data[top] = val;
			}
			else
				throw("stack overflow");

		 }
		
		void pop()  {
			if (top == -1) {
				throw ("stack over flow");

			}
			--top;

		}
		bool empty() {
			if (top > 0)
				return false;
			else
				return true;

		}
		int size  () const {
			return top + 1;

		}
		T toop() const {
			if (top > -1)
				return this->data[top];
		}
template <typename U>
 friend bool operator== (const stack <U>& lhs, const stack <U >& rhs);
	};
	// non-member functions 
	template<typename U>

	bool operator== (const stack <U> & lhs, const stack <U >& rhs) {
		if (lhs.top != rhs.top) {
			return false;

		}
		for (int i = 0;i < lhs.top;i++) {
			if (lhs.data[i] != rhs.data[i]) {
				return false;

			}

		}
		return true;
	}
}