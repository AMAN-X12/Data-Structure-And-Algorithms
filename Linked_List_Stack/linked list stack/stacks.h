namespace cs 
{
	template <typename T >
	struct nodes {
		T val;
		nodes <T>* next;

	};

	template <typename T>

	class stacks {
	private:
		nodes <T>* top;
		int   n;
	public:
		stacks() {
			this->top = nullptr;
			this->n = 0;

		}
	/*	~stacks() {
			while (!empty()) {
				pop();
			}
		}*/
		stacks(const stacks<T>& rhs) {
			this->top = nullptr;
			operator=(rhs);
		}
		void operator = (const stacks<T>& rhs) {
			if (rhs->top != nullptr) {
				this->top = new nodes<T>;
				this->top->val = rhs->top->val;
				

				// using two pointers to store rest of the nodes 
			nodes<T> *	current;
			nodes<T> *	rhscurrent;

			current = this->top;
			rhscurrent = rhs.top;


			while (rhscurrent != nullptr) {
				current->next = new nodes <T>;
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
		void push( T val) {
			++this->n;
			nodes<T>* temp;
			temp = new nodes<T>;
			temp->val = val;
			if (this->top == nullptr) {  // means empty 
				temp->next = nullptr;  // first value 

			}
			else {
				temp->next = this->top;
			}
			this->top = temp;

		}
	};
} // namespace end