#pragma once
#include <string>
using namespace std;

// =====================================================================
// Product -- one product of the catalogue
// =====================================================================
// Each product is allocated ONCE (with new). Every list that needs it
// (catalogue, sort report, cart lines) stores a Product* to it.

class Product
{
private:
	int ID;
	string Name;
	string Category;
	int  Price;
	int Stock;     // never negative
public:
	Product();
	Product(int id, string name, string category, int price, int stock);
	~Product();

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
	bool decreaseStock(int amount); // false (and no change) if not enough stock
};

// ---------------------------------------------------------------------
// Bodies. Marked inline because they are in a header that can be
// included from several places.
// ---------------------------------------------------------------------

inline Product::Product() : ID(0), Name(""), Category(""), Price(0), Stock(0) {}

inline Product::Product(int id, string name, string category, int price, int stock)
	: ID(id), Name(name), Category(category), Price(0), Stock(0)
{
	setPrice(price);  // the setters ignore invalid (negative) values
	setStock(stock);
}

inline Product::~Product() {}

inline int Product::getID() const { return ID; }
inline string Product::getName() const { return Name; }
inline string Product::getCategory() const { return Category; }
inline int Product::getPrice() const { return Price; }
inline int Product::getStock() const { return Stock; }

inline void Product::setID(int id) { ID = id; }
inline void Product::setName(const string& name) { Name = name; }
inline void Product::setCategory(const string& category) { Category = category; }

inline void Product::setPrice(int price) {
	if (price >= 0) Price = price;
}

inline void Product::setStock(int stock) {
	if (stock >= 0) Stock = stock;
}

inline void Product::increaseStock(int amount) {
	if (amount > 0) Stock += amount;
}

inline bool Product::decreaseStock(int amount) {
	if (amount < 0 || amount > Stock) return false; // stock can never go negative
	Stock -= amount;
	return true;
}
