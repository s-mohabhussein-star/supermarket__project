#pragma once
#include "Transaction.h"
#include "../DataStructures/Stack.h"

// =====================================================================
// TransactionManager -- the transaction history
// =====================================================================
// History (LinkedStack<Transaction*>): Undo always cancels the most
// recently created transaction, and repeated Undos go backwards one by one.
// That is Last-In-First-Out -> a stack. push and pop are O(1).
// An undone transaction is deleted; its customer keeps an UNDONE flag.

class TransactionManager {
private:
	LinkedStack<Transaction*> History;
	int nextNumber;      // number of the next transaction
	int createdCount;    // statistics: transactions created
	int undoneCount;     // statistics: transactions undone
	int revenue;         // sum of bill totals of transactions not undone

public:
	TransactionManager() : nextNumber(1), createdCount(0), undoneCount(0), revenue(0) {}

	~TransactionManager() {
		Transaction* t;
		while (History.pop(t)) delete t;
	}

	TransactionManager(const TransactionManager&) = delete;
	TransactionManager& operator=(const TransactionManager&) = delete;

	// Creates an empty transaction with the next number. The caller adds the
	// lines and then calls Commit() to push it onto the history.
	Transaction* CreateTransaction(int customerID, int counterNumber, int finishTime) {
		return new Transaction(nextNumber++, customerID, counterNumber, finishTime);
	}

	void Commit(Transaction* t) {
		if (t == nullptr) return;
		History.push(t);
		createdCount++;
		revenue += t->GetBillTotal();
	}

	// Removes the most recent transaction and returns it (nullptr if empty).
	// The caller returns its units to stock, marks the customer UNDONE,
	// then deletes it.
	Transaction* UndoLast() {
		Transaction* t = nullptr;
		if (!History.pop(t)) return nullptr;
		undoneCount++;
		revenue -= t->GetBillTotal();
		return t;
	}

	bool IsEmpty() const { return History.isEmpty(); }
	int GetHistorySize() const { return History.getSize(); }
	int GetCreatedCount() const { return createdCount; }
	int GetUndoneCount() const { return undoneCount; }
	int GetRevenue() const { return revenue; }
	const LinkedStack<Transaction*>& GetHistory() const { return History; }
};
