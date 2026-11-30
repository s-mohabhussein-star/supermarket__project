#pragma once
#include <string>
using namespace std;
#include "Shopping_Cart.h"

class Customer {
private:
	enum Type { Reg, Exp };
	Type CustomerType;
	string CheckinTS; //dummy timestamp for now
	ShoppingCart cart;
	int TotalQTY;
	int priority; //for priority later
public:
	Customer(Type type, const string& ts, ShoppingCart& cart);
	~Customer();

	Type GetCustomerType() const;
	string GetCustCheckIn() const;




};