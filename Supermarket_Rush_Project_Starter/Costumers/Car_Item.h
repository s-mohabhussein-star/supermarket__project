#pragma once
#include "..\Product\Product.h"

class CartItem {
private:
	int productID;
	int quantity;
	const Product* productptr;
public:
	CartItem(const Product& prod, int qty) {
		productID = prod.getID();
		quantity = qty;
		productptr = &prod;
	}
	int  getProductID() {
		return productID;
	}
	void setProductID(const Product& prod) {
		productID = prod.getID();
	}
	int getQuantity() {
		return quantity;
	}
	void setQuantity(int qty) {
		quantity = qty;
	}
};
