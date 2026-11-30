#pragma once
#include "..\Product\Product.h"

class CartItem {
private:
	int productID;
	int quantity;
	Product* productptr;
public:
	CartItem(const Product& prod, int qty);
	~CartItem();

	int  getProductID();
	int getQuantity();


	void setProductID(const Product& prod);
	void setQuantity(int qty);
};

