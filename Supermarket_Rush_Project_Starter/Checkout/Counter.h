#pragma once
#include <string>
using namespace std;
#include "../Costumers/Customer.h"
#include "../DataStructures/Queue.h"
class Counter {
private:
	enum Type { Reg, Exp };
	Type CounterType;
	//string OpenTime; //dummy variable for now
	//int BreakAfter;
	//int  BreakDuration;
	bool isActive;
	int customersServed;
	LinkedQueue<Customer*> CustomerQueue;
	int priority; //will be used for counter priority in the future

public:
	Counter();
	~Counter();

	//Getters
	int GetQueueSize() const;
	bool GetIsActive() const;
	int GetCustomersServed() const;
	int GetPriority() const;
	//Setters
	void setIsActive(bool active);
	void setPriority(int p);
	//Queue ops
	void EnqueueCustomer(Customer* customer);
	Customer* ServeNext();
	bool HasWaiting();
	//Display
	void DisplayQueueInfo() const;
	void DisplayCounterStatus();


};