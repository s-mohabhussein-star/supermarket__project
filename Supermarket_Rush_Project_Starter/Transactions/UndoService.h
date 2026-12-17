#pragma once
#include <string>
using namespace std;

#include "Transaction_Manager.h"
#include "../Product/ProductManager.h"
#include "../Costumers/Costumer_Manager.h"
#include "../Output/OutputManager.h"

// Undo event (Z): cancels the most recently created transaction.
// Only the stock, the history, the revenue and the customer's status change:
// times, waiting customers and counter states are NOT touched (no re-simulation).
class UndoService {
private:
    ProductManager& products;
    CustomerManager& customers;
    TransactionManager& transactions;
    OutputManager& output;

    void Log(int t, const string& text) {
        output.LogOperation("[t=" + to_string(t) + "] " + text);
    }

public:
    UndoService(ProductManager& pm, CustomerManager& cm, TransactionManager& tm, OutputManager& om)
        : products(pm), customers(cm), transactions(tm), output(om) {
    }

    UndoService(const UndoService&) = delete;
    UndoService& operator=(const UndoService&) = delete;

    // Undoes the last transaction. O(K log P) for a transaction with K lines.
    // Returns false (and logs it) if the history is empty.
    bool UndoLast(int t) {
        // Pops the newest transaction (stack: O(1)) and removes its bill from the revenue.
        Transaction* tr = transactions.UndoLast();
        if (tr == nullptr) {
            Log(t, "UNDO -> IGNORED (history is empty)");
            return false;
        }

        // 1. Return the accepted units to the stock of the products that still exist.
        DynamicArray<int> discardedID;
        DynamicArray<int> discardedQty;
        for (int i = 0; i < tr->GetLineCount(); i++) {
            const TransactionLine& line = tr->GetLine(i);
            Product* p = products.GetProductByID(line.productID);
            if (p != nullptr) {
                p->increaseStock(line.quantity);
            }
            else {                              // product was removed meanwhile
                discardedID.pushBack(line.productID);
                discardedQty.pushBack(line.quantity);
            }
        }

        // 2. Mark the customer UNDONE (it is still reported with its original times).
        Customer* customer = customers.GetCustomerByID(tr->GetCustomerID());
        if (customer != nullptr) customer->MarkUndone();

        Log(t, "UNDO T" + to_string(tr->GetNumber()) + " (customer " + to_string(tr->GetCustomerID()) + ") -> OK");
        for (int i = 0; i < discardedID.getSize(); i++)
            Log(t, "UNDO T" + to_string(tr->GetNumber()) + ": product " + to_string(discardedID[i])
                + " no longer exists, " + to_string(discardedQty[i]) + " units discarded");

        // 3. The transaction was only borrowed from the history: delete it here.
        delete tr;
        return true;
    }
};