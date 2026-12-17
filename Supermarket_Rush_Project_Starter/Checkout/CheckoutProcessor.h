#pragma once
using namespace std;

#include "Counter.h"
#include "../Utilities/Utilities.h"
#include "../Costumers/Costumer_Manager.h"
#include "../Product/ProductManager.h"
#include "../Transactions/Transaction_Manager.h"

// Starts and finishes the service of ONE customer at ONE counter.
// It knows nothing about queues or priorities (that is the scheduler's job):
// it only applies the inventory rules, the billing and the timing.
class CheckoutProcessor {
private:
    ProductManager& products;
    CustomerManager& customers;
    TransactionManager& transactions;
    Utilities& util;

public:
    CheckoutProcessor(ProductManager& pm, CustomerManager& cm, TransactionManager& tm, Utilities& u)
        : products(pm), customers(cm), transactions(tm), util(u) {
    }

    CheckoutProcessor(const CheckoutProcessor&) = delete;
    CheckoutProcessor& operator=(const CheckoutProcessor&) = delete;

    // Service START at time t. O(K log P) for a cart of K lines.
    //   - For every cart line: accepted = min(requested, current stock);
    //     the stock is deducted NOW, so two customers served at the same
    //     time can never buy the same last unit.
    //   - A line whose product does not exist is rejected completely.
    //   - The unit price is the price at this moment (later changes are ignored).
    //   - If nothing is accepted: the customer leaves UNSERVED, the counter stays
    //     free, no transaction is created and the visit does not count towards
    //     the counter's Break After. Returns false so the scheduler can give the
    //     counter to the next customer in the same time step.
    // Returns true when the counter has become Busy.
    bool StartService(Counter* counter, Customer* customer, int t) {
        if (counter == nullptr || customer == nullptr) return false;

        ShoppingCart& cart = customer->GetCart();
        int acceptedItems = 0;
        int rejectedUnits = 0;
        int billTotal = 0;

        for (int i = 0; i < cart.GetSize(); i++) {
            CartItem& line = cart.GetItem(i);
            Product* p = products.GetProductByID(line.getProductID());

            int accepted = 0;
            if (p != nullptr) {
                accepted = line.getRequestedQty() < p->getStock() ? line.getRequestedQty() : p->getStock();
                if (accepted < 0) accepted = 0;
                p->decreaseStock(accepted);              // checked: never goes negative
                line.setUnitPrice(p->getPrice());
            }
            line.setAcceptedQty(accepted);

            acceptedItems += accepted;
            rejectedUnits += line.getRequestedQty() - accepted;
            billTotal += accepted * line.getUnitPrice();
        }

        customers.AddRejectedUnits(rejectedUnits);
        customer->SetWaitTime(t - customer->GetCheckInTime());

        if (acceptedItems == 0) {
            customer->SetStatus(Customer::Unserved);
            customers.IncrementUnserved();
            return false;
        }

        // Service Time = PAY + BAG + accepted items x per-item time of THIS counter type
        int perItem = (counter->GetType() == Counter::Exp) ? util.PE : util.PS;
        int serviceTime = util.PAY + util.BAG + acceptedItems * perItem;
        int finishTime = t + serviceTime;                // = CT + WT + ST

        customer->SetStatus(Customer::InService);
        customer->SetCounterNumber(counter->GetNumber());
        customer->SetAcceptedItems(acceptedItems);
        customer->SetBillTotal(billTotal);
        customer->SetServiceTime(serviceTime);
        customer->SetFinishTime(finishTime);

        counter->SetCurrentCustomer(customer);
        counter->SetBusyUntil(finishTime);
        counter->SetState(Counter::Busy);
        return true;
    }

    // Service FINISH at time t (called when Finish Time == t). O(K).
    // Creates the transaction, moves the customer to the done list and frees the
    // counter. The break (if Break After is reached) is started by the engine.
    void CompleteService(Counter* counter, int t) {
        if (counter == nullptr) return;
        Customer* customer = counter->GetCurrentCustomer();
        if (customer == nullptr) return;

        Transaction* tr = transactions.CreateTransaction(customer->GetID(), counter->GetNumber(), t);
        ShoppingCart& cart = customer->GetCart();
        for (int i = 0; i < cart.GetSize(); i++) {
            CartItem& line = cart.GetItem(i);
            if (line.getAcceptedQty() > 0)
                tr->AddLine(line.getProductID(), line.getAcceptedQty(), line.getUnitPrice());
        }
        transactions.Commit(tr);

        customer->SetStatus(Customer::Done);
        customers.GetDoneList().insertEnd(customer);     // shared pointer, not a copy

        counter->IncrementServed();
        counter->SetCurrentCustomer(nullptr);
        counter->SetState(Counter::Free);
    }
};
