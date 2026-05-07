#pragma once



namespace cs {


	struct node {
		int val;
		node* next;

	};

	class stack
	{
	private:
		int  n;
		node* top;
		
	public:
		stack() {
			n = 0;
			top = nullptr;

		}
		void push(int val)
		{
			++this->n;
			node* temp;
			temp = new node;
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
			node* temp;
			temp = this->top;
			this->top = this->top->next;
			delete temp;
			temp = nullptr;
			--this->n;

		}

		int size() const {
			return  this->n;

		}


		int TOP() {
			if (this->top == nullptr)
				throw("underflow");
			else
				return this->top->val;
		}
		friend bool operator !=(const stack& , const stack& );
		friend bool operator <(const stack& , const stack& );
		friend bool operator >(const stack& , const stack& );
		friend bool operator >=(const stack& , const stack& );
		friend void swap( stack&,  stack&);
	};
	bool operator !=(const stack& lhs, const stack& rhs) {
		node* ltop, * rtop;
		ltop = lhs.top;
		rtop = rhs.top;
		while (ltop != nullptr || rtop != nullptr) {
			if (ltop->val  !=  rtop->val)
				return true;
			ltop = ltop->next;
			rtop = rtop->next;

		}
		return false;
	}
	bool operator <(const stack& lhs, const stack& rhs) {
		
		if (lhs.n < rhs.n)
			return true;
		else if (lhs.n > rhs.n)
			return false;
		// comparing element by element  if sizes are same
		else if (lhs.n == rhs.n) {
			node* ltop, * rtop;
			ltop = lhs.top;
			rtop = rhs.top;
			while (ltop != nullptr || rtop != nullptr) {
				if (ltop->val > rtop->val)
					return false;
				if (ltop->val < rtop->val)
					return true;

				ltop = ltop->next;
				rtop = rtop->next;
			}
		}
		
		return false;
	}

	bool operator >(const stack& lhs, const stack& rhs) {
		return !(lhs < rhs);
	}
	bool operator >=(const stack& lhs, const stack& rhs) {
		if ((lhs > rhs || !(lhs != rhs)) && !(lhs < rhs)) {
			return true;
		}
		else return false;
	}
	void swap( stack& lhs,  stack& rhs) {
		node* temp;
		temp = lhs.top;
		lhs.top = rhs.top;
		rhs.top = temp;
		
		temp = nullptr;
	}
}
