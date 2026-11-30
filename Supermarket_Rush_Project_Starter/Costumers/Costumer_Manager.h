#pragma once
#include "Customer.h"
using namespace std;
#include <string>

class CustomerManager {
private:
	DynamicArray<Customer*> Customers;
	int nextCustomerID;

public:
	CustomerManager();
	~CustomerManager();

	//Customer Creation and finding
	Customer* CreateCustomer(Type type, const string& ts, ShoppingCart& cart);
	Customer* GetCustomerByIndex(int index);

	//Update
	void UpdateCustomer(Type type, const string& ts, ShoppingCart& cart);

	//Retrieving
	int GetTotalCustomers() const;
	Customer* GetCustomer(int index);


};