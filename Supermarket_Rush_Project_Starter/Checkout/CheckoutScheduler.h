#pragma once
#include <iostream>
#include "../Utilities/Utilities.h"
#include "../DataStructures/Priority Queue.h"
#include "../DataStructures/DynamicArray.h"
#include "../Costumers/Costumer_Manager.h"
#include "Counter Manager.h"
#include "CheckoutProcessor.h"

using namespace std;

class CheckoutScheduler {
private:
    CounterManager& counterManager;
    CustomerManager& customerManager;
    CheckoutProcessor& checkoutProcessor;
    Utilities& util;

    // ====== START: Norhan's Tasks (Express Priority Queue) ======
    PriorityQueue<Customer*> expressQueue;
    

    // Helper for regular customers waiting when no counter is open yet
    DynamicArray<Customer*> pendingRegular;

    // Helper to find the open regular counter with the minimum load
    Counter* FindShortestRegularCounter() const {
        Counter* best = nullptr;
        int minLoad = -1;
        int totalCounters = counterManager.GetTotalCounters();

        for (int i = 0; i < totalCounters; i++) {
            Counter* cnt = counterManager.GetCounter(i);
            if (cnt == nullptr) continue;
            if (cnt->GetType() != Counter::Reg || cnt->GetState() == Counter::NotOpen) continue;

            int load = cnt->GetLoad();
            if (best == nullptr || load < minLoad) {
                best = cnt;
                minLoad = load;
            }
        }
        return best;
    }

public:
    // Constructor matching SimulationEngine.h
    CheckoutScheduler(CounterManager& cm, CustomerManager& custm, CheckoutProcessor& cp, Utilities& u)
        : counterManager(cm), customerManager(custm), checkoutProcessor(cp), util(u) {}

    // Priority Equation: earlier check-in time & fewer items = higher priority
    int CalculateExpressPriority(Customer* c) const {
        if (c == nullptr) return 0;
        int checkIn = c->GetCheckInTime();
        int items = c->GetTotalItems();
        return 100000 - (10 * checkIn + 2 * items);
    }

    // Add customer to store-wide Express Priority Queue
    void EnqueueExpressCustomer(Customer* c) {
        if (c == nullptr) return;
        int prio = CalculateExpressPriority(c);
        c->SetPriority(prio);
        c->SetQueueCounterNumber(0);
        expressQueue.enqueue(c, prio);
    }

    // Remove & return highest-priority Express customer (or nullptr if empty)
    Customer* DequeueExpressCustomer() {
        Customer* c = nullptr;
        expressQueue.dequeue(c);
        return c;
    }

    bool HasExpressWaiting() const {
        return !expressQueue.isEmpty();
    }

    // Move customer from Regular Counter Queue to Express Priority Queue (Manual or Auto)
    bool EscalateCustomer(Customer* c, bool automatic) {
        if (c == nullptr) return false;
        if (c->GetStatus() != Customer::Waiting || c->GetCustomerType() == Customer::Exp) {
            return false;
        }

        int counterNum = c->GetQueueCounterNumber();
        Counter* regCounter = counterManager.GetCounterByNumber(counterNum);
        if (regCounter == nullptr) return false;

        if (!regCounter->RemoveCustomer(c)) return false;

        // Preserve original CheckInTime & cart, update type & flags
        c->Escalate(automatic);

        // Insert into Express Priority Queue using original arrival time & item count
        EnqueueExpressCustomer(c);
        return true;
    }

    // Step 2 helper called by SimulationEngine.h: move pending regular customers to open counters
    void FlushPending() {
        for (int i = 0; i < pendingRegular.getSize(); ) {
            Customer* c = pendingRegular[i];
            Counter* bestReg = FindShortestRegularCounter();
            if (bestReg != nullptr) {
                bestReg->EnqueueCustomer(c);
                c->SetQueueCounterNumber(bestReg->GetNumber());
                pendingRegular.removeAt(i);
            } else {
                i++;
            }
        }
    }

    // Step 4 called by SimulationEngine.h: Automatic Escalation for waiting >= util.AutoE
    void AutoEscalate(int t) {
        int totalCounters = counterManager.GetTotalCounters();
        for (int i = 0; i < totalCounters; i++) {
            Counter* cnt = counterManager.GetCounter(i);
            if (cnt == nullptr || cnt->GetType() != Counter::Reg) continue;

            LinkedQueue<Customer*>& q = cnt->GetQueue();
            int qSize = q.getSize();
            DynamicArray<Customer*> toEscalate;

            // Rotate through the queue to inspect customers without losing order
            for (int k = 0; k < qSize; k++) {
                Customer* c = nullptr;
                q.dequeue(c);
                if (c != nullptr) {
                    q.enqueue(c);
                    if ((t - c->GetCheckInTime()) >= util.AutoE) {
                        toEscalate.pushBack(c);
                    }
                }
            }

            for (int j = 0; j < toEscalate.getSize(); j++) {
                EscalateCustomer(toEscalate[j], true);
            }
        }
    }

    // Step 5 called by SimulationEngine.h: assign free counters (Express customers first)
    void AssignCounters(int t) {
        int totalCounters = counterManager.GetTotalCounters();
        for (int i = 0; i < totalCounters; i++) {
            Counter* cnt = counterManager.GetCounter(i);
            if (cnt == nullptr || cnt->GetState() != Counter::Free) continue;

            Customer* nextCust = nullptr;
            if (cnt->GetType() == Counter::Exp) {
                if (HasExpressWaiting()) {
                    nextCust = DequeueExpressCustomer();
                } else {
                    // If no Express waiting, help a regular counter queue
                    for (int r = 0; r < totalCounters; r++) {
                        Counter* regCnt = counterManager.GetCounter(r);
                        if (regCnt != nullptr && regCnt->GetType() == Counter::Reg && regCnt->HasWaiting()) {
                            nextCust = regCnt->DequeueCustomer();
                            break;
                        }
                    }
                }
            } else {
                // Regular counter serves from its own queue
                if (cnt->HasWaiting()) {
                    nextCust = cnt->DequeueCustomer();
                }
            }

            if (nextCust != nullptr) {
                checkoutProcessor.StartService(cnt, nextCust, t);
            }
        }
    }

    // Called by SimulationEngine::IsFinished()
    bool HasWaiting() const {
        if (HasExpressWaiting() || pendingRegular.getSize() > 0) return true;
        int totalCounters = counterManager.GetTotalCounters();
        for (int i = 0; i < totalCounters; i++) {
            Counter* cnt = counterManager.GetCounter(i);
            if (cnt != nullptr && cnt->HasWaiting()) return true;
        }
        return false;
    }
};
   
