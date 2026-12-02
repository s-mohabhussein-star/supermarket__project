#pragma once
#include <iostream>
using namespace std;
#include "Customer.h"
#include "../DataStructures/DynamicArray.h"
#include "../DataStructures/Priority Queue.h"
#include "../DataStructures/LinkedList.h"

// =====================================================================
// CustomerManager -- owns every customer and the customer-wide lists
// =====================================================================
// allCustomers (DynamicArray<Customer*>):
//   Owns every customer, so each one is deleted exactly once at the end.
//   Leave/Urgent events find a customer by ID. IDs are sequence numbers,
//   so the customer with ID k is usually at index k-1: O(1) lookup.
// expressQueue (PriorityQueue<Customer*>):
//   All waiting Express customers, shared by every counter. The next one to
//   serve is always at the front: O(1).
// doneList (LinkedList<Customer*>):
//   Finished customers, kept sorted by FT, then items, then ID, which is
//   exactly the output file order. They are not deleted until the output
//   file is written (Undo can still mark them UNDONE).
// In-service customers are NOT a separate list: each busy counter points
// to its current customer.

class CustomerManager {
private:
	DynamicArray<Customer*> allCustomers;
	PriorityQueue<Customer*> expressQueue;
	LinkedList<Customer*> doneList;

	
	int leftCount;
	int unservedCount;
	int rejectedUnits;

public:
	CustomerManager() : leftCount(0), unservedCount(0), rejectedUnits(0) {}

	~CustomerManager() {
		for (int i = 0; i < allCustomers.getSize(); i++) delete allCustomers[i];
	}

	CustomerManager(const CustomerManager&) = delete;
	CustomerManager& operator=(const CustomerManager&) = delete;

	
	void AddCustomer(Customer* c) {
		if (c != nullptr) allCustomers.pushBack(c);
	}

	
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

	
	PriorityQueue<Customer*>& GetExpressQueue() { return expressQueue; }
	LinkedList<Customer*>& GetDoneList() { return doneList; }

	
	void IncrementLeft() { leftCount++; }
	void IncrementUnserved() { unservedCount++; }
	void AddRejectedUnits(int n) { if (n > 0) rejectedUnits += n; }
	int GetLeftCount() const { return leftCount; }
	int GetUnservedCount() const { return unservedCount; }
	int GetRejectedUnits() const { return rejectedUnits; }

	// Checkpoint 2:
	//   int ComputePriority(const Customer* c) const;  // the Express priority equation
	//   void AddToDone(Customer* c);                    // insertSorted by FT, items, ID
};
