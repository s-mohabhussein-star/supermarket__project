#pragma once
#include <iostream>
using namespace std;
#include "Car_Item.h"
#include "../DataStructures/DynamicArray.h"


class ShoppingCart {
private:
	DynamicArray<CartItem> items;
public:
	ShoppingCart() : items(4) {}

	void AddItem(int productID, int qty) {
		items.pushBack(CartItem(productID, qty));
	}

	int GetSize() const { return items.getSize(); }

	// Access a line by index (to read it, or to set the accepted quantity).
	CartItem& GetItem(int index) { return items[index]; }
	const CartItem& GetItem(int index) const { return items[index]; }

	// Number of Items = sum of all requested quantities
	int TotalQuantity() const {
		int total = 0;
		for (int i = 0; i < items.getSize(); i++) total += items[i].getRequestedQty();
		return total;
	}

	// Sum of accepted quantities (filled in checkpoint 2)
	int AcceptedQuantity() const {
		int total = 0;
		for (int i = 0; i < items.getSize(); i++) total += items[i].getAcceptedQty();
		return total;
	}

	void DisplayCart() const {
		for (int i = 0; i < items.getSize(); i++)
			cout << " (" << items[i].getProductID() << " x" << items[i].getRequestedQty() << ")";
	}
};
