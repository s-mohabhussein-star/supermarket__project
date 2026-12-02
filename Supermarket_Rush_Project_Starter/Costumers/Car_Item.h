#pragma once


class CartItem {
private:
	int productID;
	int requestedQty;  // quantity in the input file
	int acceptedQty;   // min(requested, stock) when service starts (checkpoint 2)
	int unitPrice;     // product price when service starts (checkpoint 2)
public:
	CartItem() : productID(0), requestedQty(0), acceptedQty(0), unitPrice(0) {}
	CartItem(int pid, int qty) : productID(pid), requestedQty(qty), acceptedQty(0), unitPrice(0) {}

	int getProductID() const { return productID; }
	int getRequestedQty() const { return requestedQty; }
	int getAcceptedQty() const { return acceptedQty; }
	int getUnitPrice() const { return unitPrice; }
	int getRejectedQty() const { return requestedQty - acceptedQty; }

	void setAcceptedQty(int qty) { acceptedQty = (qty < 0) ? 0 : qty; }
	void setUnitPrice(int price) { unitPrice = (price < 0) ? 0 : price; }
};
