
#include <iostream>
#include"link_list.h"
#include <string>
struct book {
	std::string name;
	int id;

};
int main()
{
	try {
		/*link_list<int> obj;
		obj.push_begin(1);
		obj.push_begin(2);
		obj.push_begin(3);

		//std::cout << obj.front();
		//obj.pop_front();

		std::cout << obj.front();
		obj.pop_front();
		std::cout << obj.front();
		obj.pop_front();
		std::cout << obj.front();
		obj.pop_front();
		std::cout << obj.front();
		obj.pop_front();
		std::cout << obj.front();
		obj.pop_front();

		*/
		link_list<book>obj1;

		book b1, b2, b3;
		b1.id = 1;b1.name = "aman";
		b2.id = 2;b2.name = "ama";
		b3.id = 3;b3.name = "am";
		obj1.push_begin(b1);
		obj1.push_begin(b2);
		obj1.push_begin(b3);
		link_list<book>::iterator obj2;
	
		obj2 = obj1.begin();
		while (obj2 != obj1.end())
		{
			
			std::cout << (*obj2).id << " " << (*obj2).name;
			++obj2;

		}
	}
	catch (const char* msg) {
		std::cout << msg << std::endl;
	}

}
