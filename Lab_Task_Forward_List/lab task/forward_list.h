#include"node.h"

template <typename T>
class forward_List {
private:
	Node<T>* front;
	int num;

public:

	// Constructor
	forward_List() {
		this->front = nullptr;
		num = 0;
	}

	// Push Function
	void push_front(T data) {
		Node<T>* temp;
		temp = new Node<T>;
		temp->data = data;
		temp->next = this->front;
		this->front = temp;
		num++;
	}

	// Pop function
	void pop_front() {
		if (this->front == nullptr) {
			throw("underflow!");
		}

		Node<T>* temp;
		temp = this->front;
		this->front = temp->next;
		delete temp;
		num--;
	}

	// Iterator to end 
	T* end() {
		Node<T>* temp;
		temp = this->front;
		if (temp == nullptr) {
			throw ("Error. list empty.");
		}
		while (temp != nullptr && temp->next != nullptr) {
			temp = temp->next;
		}
		return &temp->data;
	}

	void resize(const T& count) {
		if (this->num == count) {
			return;
		}
		if (this->num < count) {

			while (this->num != count) {
				Node<T>* temp;
				temp = this->front;
				while (temp != nullptr && temp->next!=nullptr) {
					temp = temp->next;
				}
				Node<T>* newNode;
				newNode = new Node<T>;
				newNode->data = T();
				newNode->next = nullptr;
				temp->next = newNode;
				++this->num;
			}
		}
		else if (this->num > count) {
			
			Node <T>* temp;
			temp = this->front;
			Node<T>* enD;
			enD = nullptr;
			int c = 0;
			while (c != count) {
				if (c == count - 1) {
					enD = temp;
					enD->next = nullptr;

				}
				temp = temp->next;
				c++;
			}
			while (temp != nullptr) {
				Node<T>* n;
				n = temp;
				temp = temp->next;
				delete n;
			}
			this->num = c;
			}
			

		}
		
	void unique() {
		Node <T>* temp, *d;
		temp = this->front;
		while (temp != nullptr&& temp->next != nullptr) {
			if (temp->data == temp->next->data) {
				d = temp->next;
				temp = d->next;
				delete d;
				--this->num;
			}
			else
			temp = temp->next;
		}
	}
			
		
	void merge(forward_List& obj) {
		if (this == &obj) {
			return;
		}
		if (this->front == nullptr) {
			this->front = obj.front;
	 obj.front=nullptr;
	 this->num = obj.num;
	 return;
		}
		if (obj.front == nullptr) {
			return;
		}
		if (this->front->data > *obj.end()) {
			Node <T>* temp = this->front;
			Node<T>* r = obj.front;
			while (r != nullptr && r->next != nullptr) {
				r = r->next;
			}
			r->next = temp;
			obj.front = nullptr;
			this->num += obj.num;
			obj.num = 0;
			return;
	}
		if ( *obj.end() < this->front->data) {
		
			Node<T>* r = this->front;
			while (r != nullptr && r->next != nullptr) {
				r = r->next;
			}
			r->next = obj.front;
			obj.front = nullptr;
			this->num += obj.num;
			obj.num = 0;
			return;
		}

		Node<T>* l, *r,* prev;
		l = this->front;
		r = obj.front;
		prev = nullptr;
		while (r != nullptr) {
			while (l != nullptr && l->data <= r->data) {
				prev = l;
				l = l->next;
			}
			Node<T>* rnext = r->next;
			if (prev != nullptr) {
				prev->next = r;

			}
			else {
				this->front = r;
			}
			r->next = l;
			prev = r;
			r = rnext;
		}
		this->num += obj.num;
		obj.front = nullptr;
		obj.num = 0;

	}

	




	void display() {
		Node<T>* temp = this->front;
		while (temp != nullptr) {
			std::cout << temp->data << " ";
			temp = temp->next;
		}
		std::cout << std::endl;
	}
};

