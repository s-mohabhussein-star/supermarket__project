#pragma once
#include <string>
using namespace std;
#include "Car_Item.h"
#include "..\DataStructures\DynamicArray.h"

class ShoppingCart {
private:
	DynamicArray<CartItem> items;
public:
	ShoppingCart() : items(10) {} // start with 10
	void AddItem(const Product& prod, int qty);
	bool RemoveItem(int index);
	bool GetItem(int index, CartItem& outItem);
	void clearCart(); //for a leaving customer

	int GetSize() const;
	int TotalQuantity() const; //for bagging later

	void DisplayCart() const;


};

