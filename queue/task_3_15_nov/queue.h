#pragma once
//using templates
template<typename T>
class queue
{
private:
	int n, size;
	T F, B;
	T* data;
	template<typename U>
	friend bool operator==(const queue<U>& obj1, const queue<U>obj2);
	template<typename U>
	friend bool operator<(const queue<U>& obj1, const queue<U>obj2);
public:
	queue(const int s) {
		n = 0;
		size = s;
		F = B = -1;
		data = new T[size];
	}
	void push( const T &val) {
		if (this->n==this->size)
			throw ("overflow");
		this->B = (this->B + 1) % this->size;
		
		this->data[this->B] = val;
		++this->n;
	}
};
template<typename U>
 bool operator==(const queue<U>& obj1, const queue<U>obj2) {
	 if (obj1.size != obj2.size)
		 return false;
	 if (obj1.n != obj2.n)
		 return false;
	 for (int i = 0;i < obj1.size;i++) {
		 if (obj1.data[i] != obj2.data[i])
			 return false;
	 }
	 return true;
}

 
 template<typename U>
 bool operator<(const queue<U>& obj1, const queue<U>obj2) {
	 if (obj1.size < obj2.size)
		 return true;
	 if (obj1.n < obj2.size)
		 return true;
	 for (int i = 0;i < obj1.size;i++) {
		 if (obj1.data[i] < obj2.data[i])
			 continue;
		 else
			 return  false;
		 
	 }
	 return true;
 }