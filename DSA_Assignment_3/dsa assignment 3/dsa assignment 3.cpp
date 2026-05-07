
#include <iostream>
#include <list>
#include <fstream>
#include <string>



// structure of the inventor system 
struct garment {
	int id;
	std::string name;
	std::string category;
	std::string size;
	int price;

};

// prototypes
bool checkingRepeatingId(int identification, std::list<garment>& obj);
void addingRecord (std::list<garment>& obj, garment& temp);
void deletingRecord (std::list<garment>& obj, int identification);
void modifyingRecord(std::list<garment>& obj, int identification);
void searchRecord(std::list<garment >& obj, int identification);
void help();
void loadToFile(std::list<garment>& obj,std::ofstream& file);
void ReadFromFile(std::list<garment>& obj, std::ifstream& file);
void importFromCsv(std::list<garment>& obj, std::ifstream& file);
void exportToCsv(std::list<garment>& obj, std::ofstream& file);
// function prototype for part when user dont enter commands
void addingRecords(std::list<garment>& obj);
void modifyingRecords(std::list<garment>& obj);
void searchingRecords(std::list<garment>& obj);
void deletingRecords(std::list<garment>& obj);
void importFromCsv(std::list<garment>& obj);
void exportToCsv(std::list<garment>& obj);

int main(int argc , char * ar[])
{
	std::ifstream binary;
	std::ofstream bin1;
	garment temp;
	std::list <garment>obj;   // create the object of garment 
	// as teh program starts we put our previous data from file to list 
	try { ReadFromFile(obj, binary); }
	catch (const char* msg) {
		std::cout << msg << std::endl;
	}
	char option;
	if (argc > 1) {
		
		try {
			
			if (argc == 7) // means it has the data for all the five parts and teh first one is teh name of the file and second one is teh function name 
			{
				std::string i = ar[2];
				temp.id = std::stoi(i);
				temp.name = ar[3];
				temp.category = ar[4];
				temp.size = ar[5];
				temp.price = std::stoi(ar[6]);


				if (std::string(ar[1]) == "add") {
					addingRecord(obj, temp);
					// storing again the data into the file 
					loadToFile(obj, bin1);
				}

			}
			if (argc == 3) // for deleteition here we have one for  id for deletition 1 for file name and 1 for command name 
			{
				std::string i = ar[2];
				if (std::string(ar[1]) == "delete") {
					temp.id = std::stoi(i); // here we have teh id in this index
					deletingRecord(obj, temp.id);
					loadToFile(obj, bin1);
				}
				else if (std::string(ar[1]) == "modify") {
					temp.id = std::stoi(i);
					modifyingRecord(obj, temp.id);
					loadToFile(obj, bin1);  // storing updated data to file 

				}
				else if (std::string(ar[1]) == "help") {
					help();
				}
				else if (std::string(ar[1]) == "search") {
					temp.id = std::stoi(i);
					searchRecord(obj, temp.id);
				}
				else if (std::string(ar[1]) == "import") {
					// here the ar[2] contains teh csv file 
					std::string csvName = ar[2];
					std::ifstream csv;
					csv.open(csvName);
					importFromCsv(obj, csv);
					loadToFile(obj, bin1);  // updating data into the binary file
				}
				else if (std::string(ar[1]) == "export") {
					// here the ar[2] contains teh csv file 
					std::string csvName = ar[2];
					std::ofstream csv;
					csv.open(csvName);
					exportToCsv(obj, csv);

				}

			}

		}
		catch (const char* msg) {
			std::cout << msg << std::endl;
		}
	}
	else {
		std::cout << "non command line part executed" << std::endl;
		char condition;
		try {
			do {
				std::cout << "for add record press 1 " << std::endl;
				std::cout << "for modify record press 2 " << std::endl;
				std::cout << "for delete record press 3 " << std::endl;
				std::cout << "for search record press 4 " << std::endl;
				std::cout << "for getting help press 5 " << std::endl;
				std::cout << "for import from csv file press 6 " << std::endl;
				std::cout << "for export to csv file press 7 " << std::endl;
				std::cout << "enter your choice" << std::endl;
				std::cin >> condition;
				switch (condition) {
				case '1':
					addingRecords(obj);
					loadToFile(obj, bin1);
					break;
				case '2':
					modifyingRecord(obj);
					loadToFile(obj, bin1);
					break;
				case '3':
					deletingRecord(obj);
					loadToFile(obj, bin1);
					break;
				case '4':
					searchRecord(obj);
					break;
				case '5':
					help();
					break;
				case '6':
					importFromCsv(obj);
					loadToFile(obj, bin1);  // store again in binary file
					break;
				case '7':
					exportToCsv(obj);
					break;
				}
				std::cout << "enter y if you want to continue else press any other thing" << std::endl;
				std::cin >> option;
			} while (option == 'y');
		}
		catch (const char* msg) {
			std::cout << msg << std::endl;
		}
	}
	return 0;
}



// function bodies 
bool checkingRepeatingId(int identification, std::list<garment>& obj) {
	auto it = obj.begin();
	while (it != obj.end()) {
		if (it->id == identification) {
			return true;
		}
		++it;
	}
	return false;
}
void addingRecord(std::list<garment>& obj, garment& temp ) {
	if (checkingRepeatingId(temp.id, obj)) {
	throw("id already exists cant insert thsi record ");
	}
	else {
		obj.push_back(temp);
	}
}
void deletingRecord(std::list<garment>& obj, int identification) {
  // checking if teh id exists or not
	auto it = obj.begin();
	while (it != obj.end()) {
		if (it->id == identification) {
			obj.erase(it);
			return;
		}
		++it;
	}
}
void modifyingRecord(std::list<garment>& obj, int identification) {
	// checking if teh id exists or not
	auto it = obj.begin();
	while (it != obj.end()) {
		if (it->id == identification) {
			std::cout << "id found " << std::endl;
			std::cout << "record for teh particular id is " << it->name << " : " << it->category << " : " << it->size << " : " << it->price << std::endl;

			std::cout << "enter teh new record  in order name/category/size/price" << std::endl;
			std::cin >> (*it).name;
			std::cin.ignore();
		std::cout << "enter the category of your inventory example shirts etc" << std::endl;
		std::cin >> it->category;
		std::cout << "enter the sizes of your inventory example l,xl,s etc" << std::endl;
		std::cin >> it->size;
		std::cout << "enter the price " << std::endl;
		std::cin >> it->price;

		std::cout << "record modified successfully" << std::endl;
		return;
		}
		++it;
	}

}
void searchRecord(std::list<garment >& obj, int identification) {
	// checking if teh id exists or not
	auto it = obj.begin();
	while (it != obj.end()) {
		if (it->id == identification) {
			std::cout << "id found " << std::endl;
			std::cout << "record for teh particular id is " << "id is : " << it->id << "\n name is  " << it->name << "\n category is " << it->category << "\n size is " << it->size << "\n price is  " << it->price << std::endl;
			return; // we stops the while loop here 
		}
		++it; // in case if teh if condition doesnot trigered
	}
	std::cout << "id not found" << std::endl;
}
void help() {
	std::cout << "\t\t it is a  garment inventory system same as amazon inventory it has the data for all teh vndors and every vendor can access its inventory ... \nyou as a vendor can add new records , deletes teh previous selected record   , modify the record , search the particular record ....\n one thing in general is that it has every record taht a vendor holds in its inventory has a unique id and the id cant be repeated also,\n if teh vendor has some previous information stored in a file (in our program it is binary ) teh program whn starts put the data from there first in to presence(put it into list ) and then proceed" << std::endl;
}
void loadToFile(std::list<garment>& obj,std::ofstream& file) {
	// loading data to file 
	file.open("data.txt", std::ios::binary | std::ios::out | std::ios::trunc);
	if (!file.is_open()) {
		throw ("cant open file ");
	}
	
	auto it = obj.begin();
	while (it != obj.end()) {
		(file.write((char*)&(*it), sizeof(garment))); 
		++it;
	}
	file.close();
}
void ReadFromFile(std::list<garment>&obj,std::ifstream& file) {
	// loading data to file 
	garment t;
	file.open("data.txt", std::ios::binary);
	if (!file.is_open()) {
	// means we dont have file so we first create it
		std::ofstream o;
		o.open("data.txt", std::ios::binary);
		o.close(); 
		//now again trying to open file 
		file.open("data.txt", std::ios::binary);
	}
	file.seekg(0, std::ios::end);
	int n = file.tellg();
	file.seekg(0, std::ios::beg); // tells whether th file is empty or not
	if (n == 0) {
		return;// as theres no content
	}
	else {
		while (file.read((char*)&t, sizeof(garment))) {
			obj.push_back(t);
		}
	}
	file.close();
}
void importFromCsv(std::list<garment>& obj, std::ifstream& file) {
	if (!file.is_open()) {
		throw("cant open teh given csv file for importing processs");
	   }
	garment tempobj;
	std::string l;
	int size = 0;
	while (getline(file, l)) {
		size = l.find(','); // finding this using find func of string
		std::string id;
		id = l.substr(0, size);

		tempobj.id = stoi(id);

		l.erase(0, size + 1);
		// we use string here cause the substr fun returns a string not a char *  whuch is  compatiable to  work with  strcpy func
		size = l.find(',');
		std::string name = l.substr(0, size);
		tempobj.name= name;
		l.erase(0, size + 1);
		size = l.find(',');
		std::string category = l.substr(0, size);
		tempobj.category= category;
		l.erase(0, size + 1);
		size = l.find(',');
		std::string sizes = l.substr(0, size);
		tempobj.size= sizes;
		l.erase(0, size + 1);
		// now we have only one value which is int so
		int s = l.find('\n');
		std::string po = l.substr(0, s);
		tempobj.price = stoi(po);
		obj.push_back(tempobj);
	}
	file.close();
}
void exportToCsv(std::list<garment>& obj, std::ofstream& file) {
	if (!file.is_open()) {
		throw("cant open teh given csv file for exporting  processs");
	}
	auto it = obj.begin();
	while (it != obj.end()) {
		file << it->id << "," << it->name << "," << it->category << "," << it->size << "," << it->price << std::endl;
		++it;
	}
	
	file.close();
}

// for no command parts 
void addingRecords(std::list<garment>& obj) {
	garment temp;
	std::cout << "enter id " << std::endl;
	std::cin >> temp.id;
	if (!checkingRepeatingId(temp.id, obj)) {
		std::cout << "enter name " << std::endl;
		std::cin >> temp.name;
		std::cout << "enter category " << std::endl;
		std::cin >> temp.category;
		std::cout << "enter size " << std::endl;
		std::cin >> temp.size;
		std::cout << "enter price " << std::endl;
		std::cin >> temp.price;
		obj.push_back(temp);
	}
	else {
		std::cout << "object already exists with particular id" << std::endl;
	}
}
void modifyingRecord(std::list<garment>& obj) {
	// checking if teh id exists or not
	int identification;
	std::cout << "enter teh id number to search" << std::endl;
	std::cin >> identification;
	auto it = obj.begin();
	while (it != obj.end()) {
		if (it->id == identification) {
			std::cout << "id found " << std::endl;
			std::cout << "record for teh particular id is " << it->name << " : " << it->category << " : " << it->size << " : " << it->price << std::endl;
			std::cout << "enter teh new record  in order name/category/size/price" << std::endl;
			std::cin >> (*it).name;
			std::cin.ignore();
			std::cout << "enter the category of your inventory example shirts etc" << std::endl;
			std::cin >> (*it).category;
			std::cout << "enter the sizes of your inventory example l,xl,s etc" << std::endl;
			std::cin >> (*it).size;
			std::cout << "enter the price " << std::endl;
			std::cin >> (*it).price;

			std::cout << "record modified successfully" << std::endl;
			return;
		}
		++it;
	}

}
void deletingRecord(std::list<garment>& obj) {
	// checking if teh id exists or not
	int identification;
	std::cout << "enter teh identification number " << std::endl;
	std::cin >> identification;
	auto it = obj.begin();
	while (it != obj.end()) {
		if (it->id == identification) {
			obj.erase(it);
			return;
		}
		++it;
	}

}
void searchRecord(std::list<garment >& obj) {
	// checking if teh id exists or not
	int identification;
	std::cout << "enter identification number" << std::endl;
	std::cin >>identification;
	auto it = obj.begin();
	while (it != obj.end()) {
		if (it->id == identification) {
			std::cout << "id found " << std::endl;
			std::cout << "record for teh particular id is " << "id is : " << it->id << "\n name is  " << it->name << "\n category is " << it->category << "\n size is " << it->size << "\n price is  " << it->price << std::endl;
			return; // we stops the while loop here 
		}
		++it; // in case if teh if condition doesnot trigered
	}
	std::cout << "id not found" << std::endl;
}
void importFromCsv(std::list<garment>& obj) {
	std::ifstream file;
	file.open("exportingData.csv");
	if (!file.is_open()) {
		throw("cant open teh given csv file for importing processs");
	}
	garment tempobj;
	std::string l;
	int size = 0;
	while (getline(file, l)) {
		size = l.find(','); // finding this using find func of string
		std::string id;
		id = l.substr(0, size);

		tempobj.id = stoi(id);

		l.erase(0, size + 1);
		// we use string here cause the substr fun returns a string not a char *  whuch is  compatiable to  work with  strcpy func
		size = l.find(',');
		std::string name = l.substr(0, size);
		tempobj.name = name;
		l.erase(0, size + 1);
		size = l.find(',');
		std::string category = l.substr(0, size);
		tempobj.category = category;
		l.erase(0, size + 1);
		size = l.find(',');
		std::string sizes = l.substr(0, size);
		tempobj.size = sizes;
		l.erase(0, size + 1);
		// now we have only one value which is int so
		int s = l.find('\n');
		std::string po = l.substr(0, s);
		tempobj.price = stoi(po);
		obj.push_back(tempobj);
	}
	file.close();
}
void exportToCsv(std::list<garment>& obj) {
	std::ofstream file;
	file.open("exportingdata.csv");
	if (!file.is_open()) {
		throw("cant open teh given csv file for exporting  processs");
	}
	auto it = obj.begin();
	while (it != obj.end()) {
		file << it->id << "," << it->name << "," << it->category << "," << it->size << "," << it->price << std::endl;
		++it;
	}

	file.close();
}