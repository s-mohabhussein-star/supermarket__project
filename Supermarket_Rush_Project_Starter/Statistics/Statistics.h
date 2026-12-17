#pragma once
#include <iostream>
#include <iomanip>
using namespace std;

#include "../Costumers/Costumer_Manager.h"
#include "../Checkout/Counter Manager.h"
#include "../Transactions/Transaction_Manager.h"
#include "../Product/ProductManager.h"
#include "../DataStructures/DynamicArray.h"

// Final statistics of the output file (part 4).
// Compute() reads the managers ONCE at the end of the simulation and keeps only
// numbers (plus pointers to the zero-stock products, which are shared, not copied).
// Print() only formats those numbers, so the logic and the layout stay separate.
class Statistics {
private:
    // 1. customers (by the type they CHECKED IN with, before any escalation)
    int totalCustomers;
    int expressCustomers;
    int regularCustomers;

    // 2. outcome
    int served;       // finished service with >= 1 accepted item (includes later-UNDONE ones)
    int unserved;     // nothing could be bought: left without a counter
    int left;         // Leave event while still waiting

    // 3. counters
    int totalCounters;
    int expressCounters;
    int standardCounters;

    // 4. averages over the served customers
    double avgWait;
    double avgService;

    // 5. escalation
    int autoEscalated;
    double autoEscalatedPercent;   // relative to the total number of Regular customers

    // 6. transactions
    int transactionsCreated;
    int transactionsUndone;
    int revenue;                   // undone transactions excluded

    // 7. rejected units and products that ended with zero stock
    int rejectedUnits;
    DynamicArray<Product*> zeroStock;

public:
    Statistics()
        : totalCustomers(0), expressCustomers(0), regularCustomers(0),
        served(0), unserved(0), left(0),
        totalCounters(0), expressCounters(0), standardCounters(0),
        avgWait(0), avgService(0), autoEscalated(0), autoEscalatedPercent(0),
        transactionsCreated(0), transactionsUndone(0), revenue(0), rejectedUnits(0) {
    }

    Statistics(const Statistics&) = delete;
    Statistics& operator=(const Statistics&) = delete;

    // O(C + N + P): one pass over customers, counters and products.
    void Compute(CustomerManager& customers, CounterManager& counters,
        TransactionManager& transactions, ProductManager& products) {
        // 1. customers
        totalCustomers = customers.GetTotalCustomers();
        expressCustomers = customers.CountByOriginalType(Customer::Exp);
        regularCustomers = customers.CountByOriginalType(Customer::Reg);

        // 5. automatic escalations
        autoEscalated = 0;
        for (int i = 0; i < totalCustomers; i++)
            if (customers.GetCustomer(i)->IsAutoEscalated()) autoEscalated++;
        autoEscalatedPercent = (regularCustomers == 0) ? 0.0 : 100.0 * autoEscalated / regularCustomers;

        // 2 + 4. served customers = the done list
        served = customers.GetDoneList().getSize();
        unserved = customers.GetUnservedCount();
        left = customers.GetLeftCount();

        long totalWait = 0, totalService = 0;
        customers.GetDoneList().forEach([&](Customer* c) {
            totalWait += c->GetWaitTime();
            totalService += c->GetServiceTime();
            });
        avgWait = (served == 0) ? 0.0 : (double)totalWait / served;
        avgService = (served == 0) ? 0.0 : (double)totalService / served;

        // 3. counters
        totalCounters = counters.GetTotalCounters();
        expressCounters = counters.CountByType(Counter::Exp);
        standardCounters = counters.CountByType(Counter::Reg);

        // 6. transactions
        transactionsCreated = transactions.GetCreatedCount();
        transactionsUndone = transactions.GetUndoneCount();
        revenue = transactions.GetRevenue();

        // 7. rejected units + zero-stock products (the catalogue is sorted by ID)
        rejectedUnits = customers.GetRejectedUnits();
        zeroStock.clear();
        for (int i = 0; i < products.GetTotalNoProducts(); i++)
            if (products.GetProduct(i)->getStock() == 0) zeroStock.pushBack(products.GetProduct(i));
    }

    void Print(ostream& out) const {
        out << "--- Statistics ---" << endl;
        out << "Customers: " << totalCustomers
            << " [Express: " << expressCustomers << ", Regular: " << regularCustomers << "]" << endl;
        out << "Served: " << served << ", Unserved: " << unserved << ", Left: " << left << endl;
        out << "Counters: " << totalCounters
            << " [Express: " << expressCounters << ", Standard: " << standardCounters << "]" << endl;

        ios_base::fmtflags oldFlags = out.flags();
        streamsize oldPrecision = out.precision();
        out << fixed << setprecision(2)
            << "Avg Wait = " << avgWait << ", Avg Service = " << avgService << endl;
        out << "Auto-escalated: " << autoEscalated << " (" << setprecision(1)
            << autoEscalatedPercent << "% of Regular)" << endl;
        out.flags(oldFlags);
        out.precision(oldPrecision);

        out << "Transactions: " << transactionsCreated << ", Undone: " << transactionsUndone
            << ", Revenue: " << revenue << endl;
        out << "Rejected units: " << rejectedUnits << endl;

        out << "Zero-stock products: ";
        if (zeroStock.getSize() == 0) out << "(none)";
        for (int i = 0; i < zeroStock.getSize(); i++) {
            if (i > 0) out << ", ";
            out << zeroStock[i]->getID() << " " << zeroStock[i]->getName();
        }
        out << endl;
    }
};