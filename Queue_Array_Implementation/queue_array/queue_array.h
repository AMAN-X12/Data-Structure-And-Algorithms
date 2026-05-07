#pragma once
/* 
namespace cs {
	template <typename T>
	class queue_array
	{
	private:
		int F, B, n, size;
		T* data;
		void make_empty() {
			this->F = this->B = 0;
			this->n = 0;
		}
	public:
		queue_array(const int s = 4) {  // default value 
			F = B = 0;
			n = 0;
			size = s;
			data = new T[size + 1];  // would be size +1 as we use one index for empty checkness
		}
		~queue_array() {
			if (this->data != nullptr)
				delete[]arr;
		}
		void push(const  T& val) {
			this->B = (this->B + 1) % this->size;
			if (this->B == this->F) {
				this->B = this->B - 1;
				if(this->B == -1)
					this->B = size - 1;
				throw("queue overflow");
			}
				
			this->data[this->B] = val;
			++this->n;
		}
		void pop() {
			if (this->n = 0) {
				throw("queue underflow");

			}
			this->F = (this->F + 1) % this->size;
			--this->n;
		}
		// copy constructor
		queue_array(const queue_array<T>& rhs) {
			this->data = nullptr;
			operator=(rhs);
		}
   queue_array<T>& operator= ( const queue_array <T>&rhs){
	   if (this->data != nullptr) {
		   delete[] data;
   }
	   this->data = new T[rhs.size];
	   int i = (rhs.F + 1)%rhs.size;
	   while (i != (rhs.B + 1) % rhs.size) {
		   this->data[i] = rhs.data[i];
		   i = (i + 1) % rhs.size;
	   }
	   this->size = rhs.size;
	   this->n = rhs.n;
	   this->F = rhs.F;
	   this->B = rhs.B;
	   return *this;
   }
   T front() const {
	   if (this->F == this->B)
		   throw("queue underflow");
	   return this->data[(this->F + 1) % size];
   }
   T back() {
	   if (this->F == this->B)
		   throw("queue underflow");
	   return this->data[(this->B + 1) % size];
   }
   bool empty() const {
	   if (this->n == 0)
		   return true;
	   else
		   return false;

   } 
   int SIZE()const {
	   return this->size;

   }
   void swap(queue_array <T>&obj) {
	   swap(this->F, obj.F);
	   swap(this->B, obj.B);
	   swap(this->n, obj.n);
	   swap(this->size, obj.size);
	   swap(this->data, obj.data);

   }

	};
	
}*/


 // with out wastin any index 
  
  namespace cs{
  template <typename T>
  class queue{
  private:
  int F,B,n,size;
  T *data;
  void make_empty(){
  this->F=this->B=-1;
 this-> n=0;

  }
  template <typename U>
	  friend bool operator==(const queue<U>& obj, const queue<U>& obj1);
	 template <typename U>
	  friend bool operator!=(const queue<U>& obj, const queue<U>& obj1);
	  template <typename U>
	  friend bool operator<(const queue<U>& obj, const queue<U>& obj1);
	  template <typename U>
	  friend bool operator>(const queue<U>& obj, const queue<U>& obj1);
	  template <typename U>
	  friend bool operator>=(const queue<U>& obj, const queue<U>& obj1);
	  template <typename U>
	  friend bool operator<=(const queue<U>& obj, const queue<U>& obj1);
  public:
  queue(const int s){
  this->size=s;
  this->F=this->B=-1;
  this->n=0;
  data=new T[size];

  }
  ~queue(){
  if ( this->data!=nullptr)
  delete[] data;}
  queue(const queue<T> &obj){
  this->data=nullptr;
  operator =(obj);

  }

  void push(const T& val){
	  if (this->n == this->size)
		  throw("overflow");
  this->B=(this->B+1)%this->size;
  if ( this->B==this->F){
  --this->B;
  if (this->B == -1)
	  this->B = this->size - 1;
  throw("overflow");

  }
  this->data[this->B]=val;
  if (this->F == -1) 
  ++this->F;
  ++this->n;
 } 
 void pop(){
 if  ( this->n==0){
 throw("queue underflow");
 }
 this->F=(this->F+1)%size;
 --this->n;
 if (this->n == 0)
	 make_empty();
 }

   void swap(queue<T>&obj) {
	   swap(this->F, obj.F);
	 std::  swap(this->B, obj.B);
	   swap(this->n, obj.n);
	   swap(this->size, obj.size);
	   swap(this->data, obj.data);

   }
   
   queue<T> & operator=( const queue<T> & rhs){
   if(this->data!=nullptr)
   delete [] this->data;

   this->data=new T[rhs.size];
   int i= rhs.F;
   while(i!=this->B)
   {
   this->data[i]=rhs.data[i];
   i=(i+1)%rhs.size;
   }
   this->data[i]=rhs.data[i];
   this->size = rhs.size;
   this->n = rhs.n;
   this->F = rhs.F;
   this->B = rhs.B;
   return *this;


   }
   T front() const {
	   if (this->F == this->B)
		   throw("queue underflow");
	   return this->data[(this->F ) % size];
   }
   T back() {
	   if (this->F == this->B)
		   throw("queue underflow");
	   return this->data[(this->B ) % size];
   }
   bool empty() const {
	   if (this->n == 0)
		   return true;
	   else
		   return false;

   }
   int SIZE()const {
	   return this->size;

   }
   void display() {
	   std::cout << "obj has \n";
	   for (int i = 0;i < n;i++) {
		   std::cout << this->data[(F+i)% this->size] << " ";

	   }
	   std::cout << std::endl;
   }

  



 };

 // non member functions
 template <typename U>
bool operator==(const queue<U>& obj,const queue<U>& obj1) {
	 if (obj.size != obj1.size) {
		 return false;
	 }
	 if (obj.n != obj1.n)
		 return false;
	 for (int i = 0;i < obj.n;i++) {
		 if (obj.data[(obj.F + i) % obj.size] != obj1.data[(obj1.F + i) % obj1.size]) {
			 return false;
		 }
		
	 }
	 return true;
 }
template <typename U>
bool operator!=(const queue<U>& obj, const queue<U>& obj1) {
	return !(obj == obj1);
}
template <typename U>
bool operator<(const queue<U>& obj, const queue<U>& obj1) {
	if (obj.size < obj1.size)
		return true;
	if (obj.n < obj1.n)
		return true;
	for (int i = 0;i < obj.n; i++) {
		if (obj.data[(obj.F + i) % obj.size] > obj1.data[(obj1.F + i) % obj1.size]) {
			return false;
		}
	}
	return true;
}
template <typename U>
bool operator>(const queue<U>& obj, const queue<U>& obj1) {
	if (obj.size > obj1.size)
		return true;
	if (obj.n > obj1.n)
		return true;
	for (int i = 0;i < obj.n; i++) {
		if (obj.data[(obj.F + i) % obj.size] < obj1.data[(obj1.F + i) % obj1.size]) {
			return false;
		}
	}
	return true;
}

template <typename U>
bool operator>=(const queue<U>& obj, const queue<U>& obj1) {
	return (obj > obj1 || obj == obj1);
}
template <typename U>
bool operator<=(const queue<U>& obj, const queue<U>& obj1) {
	return (obj < obj1 || obj == obj1);
}

 }


 