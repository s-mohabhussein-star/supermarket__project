#pragma once
#include <iostream>
using namespace std;
#include "Shopping_Cart .h"

// =====================================================================
// Customer
// =====================================================================
// Allocated ONCE when its check-in event runs. After that only the
// pointer moves: counter queue / Express queue -> counter (in service)
// -> done list. It is deleted only at the end of the program.

class Customer {
public:
	enum Type { Reg, Exp };
	enum Status { Waiting, InService, Done, Left, Unserved };

private:
	//attributes
	int ID;
	Type CustomerType;  
	Type OriginalType;  //pre-escalation (transactionary purposes)    
	int CheckInTime;        
	ShoppingCart cart;

	
	Status CurrentStatus;
	int priority;
	bool autoEscalated;
	bool manuallyEscalated;
	int queueCounterNumber;

	
	int counterNumber;      
	int waitTime;           
	int serviceTime;        
	int finishTime;
	int acceptedItems;
	int billTotal;          
	bool undone;

public:
	Customer(int id, Type type, int checkInTime)
		: ID(id), CustomerType(type), OriginalType(type), CheckInTime(checkInTime),
		  CurrentStatus(Waiting), priority(0), autoEscalated(false), manuallyEscalated(false),
		  queueCounterNumber(0), counterNumber(0), waitTime(0), serviceTime(0),
		  finishTime(0), acceptedItems(0), billTotal(0), undone(false) {}

	// A customer is never copied (SHARE, MOVE, BUT DON'T COPY).
	Customer(const Customer&) = delete;
	Customer& operator=(const Customer&) = delete;

	//Gets
	int GetID() const { return ID; }
	Type GetCustomerType() const { return CustomerType; }
	Type GetOriginalType() const { return OriginalType; }
	int GetCheckInTime() const { return CheckInTime; }
	ShoppingCart& GetCart() { return cart; }
	const ShoppingCart& GetCart() const { return cart; }
	int GetTotalItems() const { return cart.TotalQuantity(); } // Number of Items
	Status GetStatus() const { return CurrentStatus; }
	int GetPriority() const { return priority; }
	bool IsAutoEscalated() const { return autoEscalated; }
	bool IsManuallyEscalated() const { return manuallyEscalated; }
	int GetQueueCounterNumber() const { return queueCounterNumber; }
	int GetCounterNumber() const { return counterNumber; }
	int GetWaitTime() const { return waitTime; }
	int GetServiceTime() const { return serviceTime; }
	int GetFinishTime() const { return finishTime; }
	int GetAcceptedItems() const { return acceptedItems; }
	int GetBillTotal() const { return billTotal; }
	bool IsUndone() const { return undone; }

	//sets
	void SetStatus(Status s) { CurrentStatus = s; }
	void SetPriority(int p) { priority = p; }
	void SetQueueCounterNumber(int n) { queueCounterNumber = n; }
	void SetCounterNumber(int n) { counterNumber = n; }
	void SetWaitTime(int wt) { waitTime = wt; }
	void SetServiceTime(int st) { serviceTime = st; }
	void SetFinishTime(int ft) { finishTime = ft; }
	void SetAcceptedItems(int n) { acceptedItems = n; }
	void SetBillTotal(int total) { billTotal = total; }
	void MarkUndone() { undone = true; }

	// Escalation process
	void Escalate(bool automatic) {
		CustomerType = Exp;
		queueCounterNumber = 0;
		if (automatic) autoEscalated = true;
		else manuallyEscalated = true;
	}

	void Display() const {
		cout << "Customer " << ID << " (" << (CustomerType == Exp ? "Express" : "Regular")
		     << ", CT=" << CheckInTime << ", items=" << GetTotalItems() << "):";
		cart.DisplayCart();
		cout << endl;
	}
};
