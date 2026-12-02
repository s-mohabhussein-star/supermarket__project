#pragma once
#include <iostream>
using namespace std;
#include "../Costumers/Customer.h"
#include "../DataStructures/Queue.h"



class Counter {
public:
	enum Type { Reg, Exp };   // Reg = Standard counter, Exp = Express counter
	enum State { NotOpen, Free, Busy, OnBreak };

private:
	// ---- From the input file ----
	int Number;               // counter number in file order (1, 2, 3, ...)
	Type CounterType;
	int OpenTime;             // OT
	int BreakAfter;           // BA: break after serving this many customers
	int BreakDuration;        // BD

	State CurrentState;
	Customer* currentCustomer;
	int busyUntil;
	int breakEndTime;
	int servedSinceBreak
	int customersServed;
	LinkedQueue<Customer*> CustomerQueue;

public:
	Counter(int number, char type, int openTime, int breakAfter, int breakDuration)
		: Number(number), CounterType(type == 'E' ? Exp : Reg), OpenTime(openTime),
		  BreakAfter(breakAfter), BreakDuration(breakDuration),
		  CurrentState(NotOpen), currentCustomer(nullptr), busyUntil(0),
		  breakEndTime(0), servedSinceBreak(0), customersServed(0) {}

	
	~Counter() {}

	Counter(const Counter&) = delete;
	Counter& operator=(const Counter&) = delete;

	// ---- Getters ----
	int GetNumber() const { return Number; }
	Type GetType() const { return CounterType; }
	int GetOpenTime() const { return OpenTime; }
	int GetBreakAfter() const { return BreakAfter; }
	int GetBreakDuration() const { return BreakDuration; }
	State GetState() const { return CurrentState; }
	Customer* GetCurrentCustomer() const { return currentCustomer; }
	int GetBusyUntil() const { return busyUntil; }
	int GetBreakEndTime() const { return breakEndTime; }
	int GetServedSinceBreak() const { return servedSinceBreak; }
	int GetCustomersServed() const { return customersServed; }
	int GetQueueSize() const { return CustomerQueue.getSize(); }
	LinkedQueue<Customer*>& GetQueue() { return CustomerQueue; }

	bool IsAvailable() const { return CurrentState == Free; }


	int GetLoad() const {
		int load = CustomerQueue.getSize();
		if (CurrentState == Busy || CurrentState == OnBreak) load++;
		return load;
	}

	//sets
	void SetState(State s) { CurrentState = s; }
	void SetCurrentCustomer(Customer* c) { currentCustomer = c; }
	void SetBusyUntil(int t) { busyUntil = t; }
	void SetBreakEndTime(int t) { breakEndTime = t; }
	void SetServedSinceBreak(int n) { servedSinceBreak = n; }
	void IncrementServed() { servedSinceBreak++; customersServed++; }

	//Queue ops
	void EnqueueCustomer(Customer* customer) { CustomerQueue.enqueue(customer); }

	// Removes and returns the front customer, or nullptr if the queue is empty.
	Customer* DequeueCustomer() {
		Customer* c = nullptr;
		CustomerQueue.dequeue(c);
		return c;
	}

	//remove for escalation or leaving event
	bool RemoveCustomer(Customer* c) { return CustomerQueue.remove(c); }

	bool HasWaiting() const { return !CustomerQueue.isEmpty(); }

	//Display
	void DisplayCounterStatus() const {
		cout << "Counter " << Number << " (" << (CounterType == Exp ? "Express" : "Standard")
		     << "): opens at t=" << OpenTime << ", break after " << BreakAfter
		     << " customers for " << BreakDuration << " steps" << endl;
	}

	void DisplayQueue() const {
		cout << "Counter " << Number << " queue: [";
		bool first = true;
		CustomerQueue.forEach([&](Customer* c) {
			if (!first) cout << ", ";
			cout << c->GetID();
			first = false;
		});
		cout << "]" << endl;
	}
};
