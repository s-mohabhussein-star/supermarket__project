#pragma once
#include <string>
using namespace std;
#include "Car_Item.h"
#include "..\DataStructures\DynamicArray.h"

class ShoppingCart {
private:
	DynamicArray<CartItem> items;
public:
	ShoppingCart() : items(10) {} // Initialize with a capacity of 10
	void addItem(const Product& prod, int qty) {
		CartItem newItem(prod, qty);
		items.pushBack(newItem);
	}
	bool removeItem(int index) {
		return items.removeAt(index);
	}
	bool getItem(int index, CartItem& outItem) const {
		return items.get(index, outItem);
	}
	int getSize() const {
		return items.size();
	}
	int TotalQuantity() const {
		int totalQty = 0;
		for (int i = 0; i < items.size(); ++i) {
			CartItem item;
			if (items.get(i, item)) {
				totalQty += item.getQuantity();
			}
		}
		return totalQty;
	}
};
