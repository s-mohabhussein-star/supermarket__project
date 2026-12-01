#pragma once
// =====================================================================
// Event_Manager.h -- owns the list of all events
// =====================================================================
// FileManager fills the events list once at startup. The simulation
// then asks, at every time step t: "give me the next event that runs
// at time t" until there are none left for t.
//
// Data structure: LinkedQueue<Event*>
//   - The input file is already sorted by timestamp, so the order we read
//     the events in is the order they run in. That's FIFO -> a queue.
//   - The only operations needed are: append at the end while loading,
//     look at the front, remove the front. All are O(1) in a linked queue.
//   - We never search or delete from the middle, so a linked list or an
//     array would offer nothing extra.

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

    // Removes and returns the front event if it runs at time t,
    // otherwise returns nullptr. O(1)
    // The caller executes the event and then deletes it.
    //
    // Usage in the simulation loop (checkpoint 2):
    //   Event* e;
    //   while ((e = eventManager.getNextEventAt(t)) != nullptr) {
    //       e->execute(...);
    //       delete e;
    //   }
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
