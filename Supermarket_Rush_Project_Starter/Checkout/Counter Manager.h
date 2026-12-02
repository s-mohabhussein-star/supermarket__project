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

	// Takes ownership of a counter allocated once with new (in file order).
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

	void DisplayAllCounterStatus() const {
		for (int i = 0; i < Counters.getSize(); i++) Counters[i]->DisplayCounterStatus();
	}

	void DisplayCounterQueues() const {
		for (int i = 0; i < Counters.getSize(); i++) Counters[i]->DisplayQueue();
	}

	
};
