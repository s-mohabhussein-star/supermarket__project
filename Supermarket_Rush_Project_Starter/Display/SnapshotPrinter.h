#pragma once
#include <iostream>
using namespace std;

#include "../Checkout/Counter Manager.h"
#include "../Costumers/Costumer_Manager.h"
#include "../Product/ProductManager.h"
#include "../Transactions/Transaction_Manager.h"
#include "../Checkout/CheckoutScheduler.h"

// Interactive mode: prints the whole system state at the end of a time step.
// It only reads the managers through their public functions and forEach.
class SnapshotPrinter {
public:
    static const int LOW_STOCK = 5;   // "low stock" threshold

    static void Print(ostream& out, int t, CounterManager& counters, CustomerManager& customers,
        ProductManager& products, TransactionManager& transactions, CheckoutScheduler& scheduler) {
        out << "\n======== Timestep " << t << " ========" << endl;

        // Counters + their queues
        for (int i = 0; i < counters.GetTotalCounters(); i++) {
            Counter* c = counters.GetCounter(i);
            out << "Counter " << c->GetNumber() << " ("
                << (c->GetType() == Counter::Exp ? "Express" : "Standard") << "): ";
            switch (c->GetState()) {
            case Counter::NotOpen: out << "not open yet (opens at t=" << c->GetOpenTime() << ")"; break;
            case Counter::Free:    out << "free"; break;
            case Counter::Busy:    out << "busy with customer " << c->GetCurrentCustomer()->GetID()
                << " until t=" << c->GetBusyUntil(); break;
            case Counter::OnBreak: out << "on break until t=" << c->GetBreakEndTime(); break;
            }
            out << "   Queue: [";
            bool first = true;
            c->GetQueue().forEach([&](Customer* cu) {
                if (!first) out << ", ";
                out << cu->GetID();
                first = false;
                });
            out << "]" << endl;
        }

        // Express customers in service order
        out << "Waiting Express: ";
        if (scheduler.GetExpressQueue().isEmpty()) out << "(none)";
        scheduler.GetExpressQueue().forEach([&](Customer* cu) {
            out << "[" << cu->GetID() << " items=" << cu->GetTotalItems() << "] ";
            });
        out << endl;

        // In service
        out << "In-Service: ";
        bool any = false;
        for (int i = 0; i < counters.GetTotalCounters(); i++) {
            Counter* c = counters.GetCounter(i);
            if (c->GetState() == Counter::Busy) {
                out << "[" << c->GetCurrentCustomer()->GetID() << " -> C" << c->GetNumber() << "] ";
                any = true;
            }
        }
        if (!any) out << "(none)";
        out << endl;

        out << "Done so far: " << customers.GetDoneList().getSize()
            << "  Transactions: " << transactions.GetHistorySize() << endl;

        out << "Low stock (<= " << LOW_STOCK << "):" << endl;
        // ProductManager prints to cout; low stock is shown there.
        products.DisplayLowStock(LOW_STOCK);
        out << "-- press Enter to continue --" << flush;
    }
};