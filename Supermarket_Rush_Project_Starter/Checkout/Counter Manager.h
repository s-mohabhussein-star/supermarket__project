#pragma once
#include "../DataStructures/DynamicArray.h"
#include "Counter.h"

class CounterManager {
private:
    DynamicArray<Counter*> Counters;
    int NextCounterID;
public:
    CounterManager();
    ~CounterManager();

    //Counter creation
    Counter* CreateCounter(Counter::Type type);

    //Queue ops
    void ShortestEnqueue(Customer* customer);
    void CounterCustomer(Customer* customer, int CounterIndex);
    Customer* ServeAtCounter(int CounterIndex);

    //status
    void Activate(int CounterIndex);
    void Deactivate(int CounterIndex);

    //Retrieving
    int GetTotalCounters() const;
    int GetActiveCounters() const;
    Counter* GetCounter(int CounterIndex) const;
    Counter* GetShortestQueueCounter() const;

    //Display
    void DisplayAllCounterStatus() const;
    void DisplayCounterQueues() const;
    void DisplayBusiestCounter() const; //i.e most elemeted queue

};