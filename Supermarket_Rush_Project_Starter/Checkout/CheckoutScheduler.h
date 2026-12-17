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
    // ====== Bonus 3: Smart Lane Switching ======
    bool switchModeEnabled;
    int switchThreshold;     // Waiting time threshold to become switch-eligible
    int numCountersDist;     // Size of the N x N distance matrix
    int** distanceMatrix;    // distanceMatrix[i][j] = walking time from counter i to j (0-indexed)

    // Helper: free distance matrix memory
    void FreeDistanceMatrix() {
        if (distanceMatrix != nullptr) {
            for (int i = 0; i < numCountersDist; i++) {
                delete[] distanceMatrix[i];
            }
            delete[] distanceMatrix;
            distanceMatrix = nullptr;
        }
        numCountersDist = 0;
    }

    // Search Algorithm: Find nearest available counter (same type preference) — O(C)
    Counter* FindNearestAvailableCounter(Counter* fromCounter) const {
        if (fromCounter == nullptr || distanceMatrix == nullptr) return nullptr;

        int fromIdx = fromCounter->GetNumber() - 1;
        if (fromIdx < 0 || fromIdx >= numCountersDist) return nullptr;

        Counter* best = nullptr;
        int minDist = -1;
        int totalCounters = counterManager.GetTotalCounters();

        for (int i = 0; i < totalCounters; i++) {
            Counter* cnt = counterManager.GetCounter(i);
            if (cnt == nullptr || cnt == fromCounter) continue;
            // Must be Free and respect the same Express/Standard preference
            if (cnt->GetState() != Counter::Free || cnt->GetType() != fromCounter->GetType()) continue;

            int toIdx = cnt->GetNumber() - 1;
            if (toIdx < 0 || toIdx >= numCountersDist) continue;

            int dist = distanceMatrix[fromIdx][toIdx];
            if (best == nullptr || dist < minDist) {
                best = cnt;
                minDist = dist;
            }
        }
        return best;
    }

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
        : counterManager(cm), customerManager(custm), checkoutProcessor(cp), util(u),
          switchModeEnabled(false), switchThreshold(5), numCountersDist(0), distanceMatrix(nullptr) {}

    // Destructor to free dynamic distance matrix memory
    ~CheckoutScheduler() {
        FreeDistanceMatrix();
    }
    const PriorityQueue<Customer*>& GetExpressQueue() const { return expressQueue; }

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

    // ====== Bonus 3: Load Distance Matrix (call only in Switch mode) ======
    void SetDistanceMatrix(int n, int** matrix, int threshold = 5) {
        FreeDistanceMatrix();
        numCountersDist = n;
        switchThreshold = threshold;
        switchModeEnabled = (n > 0 && matrix != nullptr);

        if (!switchModeEnabled) return;

        distanceMatrix = new int*[n];
        for (int i = 0; i < n; i++) {
            distanceMatrix[i] = new int[n];
            for (int j = 0; j < n; j++) {
                distanceMatrix[i][j] = matrix[i][j];
            }
        }
    }

    // ====== Bonus 3: Smart Lane Switching ======
    // Moves waiting Regular customers who exceeded switchThreshold to nearest free counter
    void TrySmartLaneSwitch(int t) {
        if (!switchModeEnabled || distanceMatrix == nullptr) return;

        int totalCounters = counterManager.GetTotalCounters();
        for (int i = 0; i < totalCounters; i++) {
            Counter* regCnt = counterManager.GetCounter(i);
            if (regCnt == nullptr || regCnt->GetType() != Counter::Reg || !regCnt->HasWaiting()) continue;

            LinkedQueue<Customer*>& q = regCnt->GetQueue();
            int qSize = q.getSize();
            DynamicArray<Customer*> candidates;

            // Rotate queue to inspect waiting customers without losing FIFO order
            for (int k = 0; k < qSize; k++) {
                Customer* c = nullptr;
                q.dequeue(c);
                if (c != nullptr) {
                    q.enqueue(c);
                    if ((t - c->GetCheckInTime()) > switchThreshold) {
                        candidates.pushBack(c);
                    }
                }
            }

            // Try to switch each eligible customer to the nearest free counter
            for (int j = 0; j < candidates.getSize(); j++) {
                Customer* c = candidates[j];
                Counter* targetCnt = FindNearestAvailableCounter(regCnt);
                if (targetCnt == nullptr) break; // No free counter available right now

                if (regCnt->RemoveCustomer(c)) {
                    int walkTime = distanceMatrix[regCnt->GetNumber() - 1][targetCnt->GetNumber() - 1];
                    c->SetQueueCounterNumber(targetCnt->GetNumber());

                    // Start service at (t + walkTime) so WT includes walking time:
                    // WT = (t + walkTime) - CT,  FT = CT + WT + ST
                    checkoutProcessor.StartService(targetCnt, c, t + walkTime);
                }
            }
        }
    }

    // Step 5 called by SimulationEngine.h: assign free counters (Express customers first)
    void AssignCounters(int t) { // avoiding counter from staying idle when customer buys nothing
        int totalCounters = counterManager.GetTotalCounters();
        for (int i = 0; i < totalCounters; i++) {
            Counter* cnt = counterManager.GetCounter(i);
            if (cnt == nullptr) continue;

            // Keep trying while the counter is still free: a customer who can buy
            // nothing (StartService returns false) must not waste the counter.
            while (cnt->GetState() == Counter::Free) { //new change here <<
                Customer* nextCust = nullptr;
                if (cnt->GetType() == Counter::Exp) {
                    if (HasExpressWaiting()) {
                        nextCust = DequeueExpressCustomer();
                    }
                    else {
                        // If no Express waiting, help a regular counter queue
                        for (int r = 0; r < totalCounters; r++) {
                            Counter* regCnt = counterManager.GetCounter(r);
                            if (regCnt != nullptr && regCnt->GetType() == Counter::Reg && regCnt->HasWaiting()) {
                                nextCust = regCnt->DequeueCustomer();
                                break;
                            }
                        }
                    }
                }
                else {
                    // Regular counter serves from its own queue
                    if (cnt->HasWaiting()) {
                        nextCust = cnt->DequeueCustomer();
                    }
                }

                if (nextCust == nullptr) break;      // nobody left for this counter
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
