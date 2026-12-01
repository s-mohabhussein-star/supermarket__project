#pragma once
#include "../DataStructures/DynamicArray.h"

// =====================================================================
// Transaction -- created when a customer finishes with >= 1 accepted item
// =====================================================================

// One accepted cart line, with the price used at service start.
struct TransactionLine {
	int productID = 0;
	int quantity = 0;   // accepted quantity
	int unitPrice = 0;  // price when the service started
};

class Transaction {
private:
	int Number;         // 1, 2, 3, ... in order of creation
	int CustomerID;
	int CounterNumber;
	int FinishTime;
	DynamicArray<TransactionLine> Lines;
	int BillTotal;      // sum of quantity x unitPrice

public:
	Transaction(int number, int customerID, int counterNumber, int finishTime)
		: Number(number), CustomerID(customerID), CounterNumber(counterNumber),
		  FinishTime(finishTime), Lines(4), BillTotal(0) {}

	Transaction(const Transaction&) = delete;
	Transaction& operator=(const Transaction&) = delete;

	void AddLine(int productID, int quantity, int unitPrice) {
		TransactionLine line;
		line.productID = productID;
		line.quantity = quantity;
		line.unitPrice = unitPrice;
		Lines.pushBack(line);
		BillTotal += quantity * unitPrice;
	}

	int GetNumber() const { return Number; }
	int GetCustomerID() const { return CustomerID; }
	int GetCounterNumber() const { return CounterNumber; }
	int GetFinishTime() const { return FinishTime; }
	int GetBillTotal() const { return BillTotal; }
	int GetLineCount() const { return Lines.getSize(); }
	const TransactionLine& GetLine(int index) const { return Lines[index]; }
};
