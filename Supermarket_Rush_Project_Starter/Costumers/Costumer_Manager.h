#pragma once
#include <iostream>
using namespace std;
#include "Customer.h"
#include "../DataStructures/DynamicArray.h"
#include "../DataStructures/Priority Queue.h"
#include "../DataStructures/LinkedList.h"


class CustomerManager {
private:
	DynamicArray<Customer*> allCustomers;
	PriorityQueue<Customer*> expressQueue;
	LinkedList<Customer*> doneList;

	// ---- Statistics ----
	int leftCount;          // customers who left (L event)
	int unservedCount;      // all cart lines rejected
	int rejectedUnits;      // total rejected units of all customers

public:
	CustomerManager() : leftCount(0), unservedCount(0), rejectedUnits(0) {}

	~CustomerManager() {
		for (int i = 0; i < allCustomers.getSize(); i++) delete allCustomers[i];
	}

	CustomerManager(const CustomerManager&) = delete;
	CustomerManager& operator=(const CustomerManager&) = delete;

	// Takes ownership of a customer that was allocated once with new.
	void AddCustomer(Customer* c) {
		if (c != nullptr) allCustomers.pushBack(c);
	}

	// O(1) when IDs are 1, 2, 3, ... in order; falls back to a linear search.
	Customer* GetCustomerByID(int id) const {
		int index = id - 1;
		if (index >= 0 && index < allCustomers.getSize() && allCustomers[index]->GetID() == id)
			return allCustomers[index];
		for (int i = 0; i < allCustomers.getSize(); i++)
			if (allCustomers[i]->GetID() == id) return allCustomers[i];
		return nullptr;
	}

	int GetTotalCustomers() const { return allCustomers.getSize(); }
	Customer* GetCustomer(int index) const { return allCustomers[index]; }

	int CountByOriginalType(Customer::Type type) const {
		int n = 0;
		for (int i = 0; i < allCustomers.getSize(); i++)
			if (allCustomers[i]->GetOriginalType() == type) n++;
		return n;
	}

	// ---- Lists used by the simulation (checkpoint 2) ----
	PriorityQueue<Customer*>& GetExpressQueue() { return expressQueue; }
	LinkedList<Customer*>& GetDoneList() { return doneList; }

	// ---- Statistics ----
	void IncrementLeft() { leftCount++; }
	void IncrementUnserved() { unservedCount++; }
	void AddRejectedUnits(int n) { if (n > 0) rejectedUnits += n; }
	int GetLeftCount() const { return leftCount; }
	int GetUnservedCount() const { return unservedCount; }
	int GetRejectedUnits() const { return rejectedUnits; }


};
