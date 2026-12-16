#pragma once


#include <iostream>
using namespace std;
#include "Event.h"
#include "../DataStructures/Queue.h"

class EventManager {
private:
    LinkedQueue<Event*> events; // events not executed yet, sorted by time

public:
    EventManager() {}

    // Deletes any events that never got executed (e.g. the program stopped early).
    ~EventManager() {
        Event* e;
        while (events.dequeue(e)) {
            delete e;
        }
    }

    // Copying would make two managers delete the same events.
    EventManager(const EventManager&) = delete;
    EventManager& operator=(const EventManager&) = delete;

    // Adds one event at the end. Only valid if events arrive in time order. O(1)
    void addEvent(Event* e) {
        if (e != nullptr) events.enqueue(e);
    }

    // True if the front event runs at time t. O(1)
    bool hasEventAt(int t) const {
        Event* front;
        return events.peek(front) && front->getTimestamp() == t;
    }

    
    Event* getNextEventAt(int t) {
        if (!hasEventAt(t)) return nullptr;
        Event* e;
        events.dequeue(e);
        return e;
    }

    // Time of the next event, or -1 if no events are left. O(1)
    int getNextEventTime() const {
        Event* front;
        if (!events.peek(front)) return -1;
        return front->getTimestamp();
    }

    // No events left: one of the conditions for ending the simulation.
    bool isEmpty() const {
        return events.isEmpty();
    }

    int getCount() const {
        return events.getSize();
    }

    // Prints every remaining event without removing it. O(n)
    void printAll(ostream& out) const {
        out << "Events (" << events.getSize() << "):" << endl;
        events.forEach([&](Event* e) {
            out << "  ";
            e->print(out);
            out << endl;
        });
    }
};
