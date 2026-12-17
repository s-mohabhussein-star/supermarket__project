#pragma once
#include <iostream>
using namespace std;
#include "../DataStructures/DynamicArray.h"
#include "Counter.h"

class CounterManager {
private:
	DynamicArray<Counter*> Counters;

public:
	CounterManager() {}

	~CounterManager() {
		for (int i = 0; i < Counters.getSize(); i++) delete Counters[i];
	}

	CounterManager(const CounterManager&) = delete;
	CounterManager& operator=(const CounterManager&) = delete;

	void AddCounter(Counter* c) {
		if (c != nullptr) Counters.pushBack(c);
	}

	int GetTotalCounters() const { return Counters.getSize(); }

	Counter* GetCounter(int index) const {
		if (index < 0 || index >= Counters.getSize()) return nullptr;
		return Counters[index];
	}

	Counter* GetCounterByNumber(int number) const { return GetCounter(number - 1); }

	int CountByType(Counter::Type type) const {
		int n = 0;
		for (int i = 0; i < Counters.getSize(); i++)
			if (Counters[i]->GetType() == type) n++;
		return n;
	}

	// Finds the open Regular counter with the lowest load.
	// Tie-break rules:
	// 1. Lower load (queue size + 1 if Busy/OnBreak)
	// 2. Prefer Free counter over Busy/OnBreak
	// 3. Lower counter number
	Counter* FindShortestRegularCounter() const {
		Counter* best = nullptr;

		for (int i = 0; i < Counters.getSize(); i++) {
			Counter* c = Counters[i];
			if (c->GetType() != Counter::Reg || c->GetState() == Counter::NotOpen) {
				continue;
			}

			if (best == nullptr) {
				best = c;
				continue;
			}

			int cLoad = c->GetLoad();
			int bestLoad = best->GetLoad();

			if (cLoad < bestLoad) {
				best = c;
			} else if (cLoad == bestLoad) {
				bool cFree = c->IsAvailable();
				bool bestFree = best->IsAvailable();
				if (cFree && !bestFree) {
					best = c;
				} else if (cFree == bestFree && c->GetNumber() < best->GetNumber()) {
					best = c;
				}
			}
		}

		return best;
	}

	// Removes a waiting customer from any Regular counter queue without breaking order.
	bool RemoveCustomerFromRegularQueue(Customer* c) {
		if (c == nullptr) return false;
		for (int i = 0; i < Counters.getSize(); i++) {
			if (Counters[i]->GetType() == Counter::Reg) {
				if (Counters[i]->RemoveCustomer(c)) return true;
			}
		}
		return false;
	}

	void DisplayAllCounterStatus() const {
		for (int i = 0; i < Counters.getSize(); i++) Counters[i]->DisplayCounterStatus();
	}

	void DisplayCounterQueues() const {
		for (int i = 0; i < Counters.getSize(); i++) Counters[i]->DisplayQueue();
	}
};
