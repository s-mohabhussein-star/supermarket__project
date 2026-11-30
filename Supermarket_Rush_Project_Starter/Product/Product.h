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
	~Product();
	Product(int id = 0, string name, string category, int price, int stock);

	int getID() const;
	string getName() const;
	string getCategory() const;
	int getPrice() const;
	int getStock() const;


	void setID(int id);
	void setName(const string& name);
	void setCategory(const string& category);
	void setPrice(int price);
	void setStock(int stock);

	void increaseStock(int amount);
	void decreaseStock(int amount);

};