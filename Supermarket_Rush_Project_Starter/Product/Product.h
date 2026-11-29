#pragma once
#include <string>
using namespace std;
class Product
{
private:
	int ID;
	string Name;
	string Category;
	int  Price;
	int Stock;
public:
	Product();
	Product(int id, string name, string category, int price, int stock);
	int getID();
	string getName();
	string getCategory();
	int getPrice();
	int getStock();
	void setID(int id);
	void setName(string name);
	void setCategory(string category);
	void setPrice(int price);
	void setStock(int stock);
	~Product();
};
