#include"stack.h"

int main()
{

	cs::stack <char>s2(5), s1(1);


	std::cout << " the  value is  " << std::endl;
	try {
		s2.push('a');
		s2.push('b');
		s2.push('c');
		s2.push('d');
		s2.push('e');
	}
	catch (const char* msg) {
		std::cout << " cant proceed ! stack ver flow here " << std::endl;

	}

	s1 = s2;

	std::cout << s1.toop() << std::endl;
	try {
		s1.pop();
	}
	catch (const char* msg) {
		std::cout << " stack under flow " << std::endl;

	}
	std::cout << s1.toop() << std::endl;
	std::cout << " size of s1 " << s1.size() << std::endl;
	std::cout << " checking if empty " << s1.empty() << std::endl;
	if (s2 == s1) {
		std::cout << "stacks are equal " << std::endl;

	}
	else
		std::cout << " stacks are not equal" << std::endl;


	return 0;


}