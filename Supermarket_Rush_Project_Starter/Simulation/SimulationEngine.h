#pragma once
#include <iostream>
#include <string>
using namespace std;

#include "../Utilities/Utilities.h"
#include "../Checkout/Counter Manager.h"
#include "../Costumers/Costumer_Manager.h"
#include "../Product/ProductManager.h"
#include "../Events/Event_Manager.h"
#include "../Transactions/Transaction_Manager.h"
#include "../File Handling/FileManager.h"
#include "../Output/OutputManager.h"
#include "../Statistics/Statistics.h"
#include "../Display/SnapshotPrinter.h"

// Modules written by the other teams (only their public functions are used here)
#include "../Checkout/CheckoutProcessor.h"   // Team 2: StartService / CompleteService
#include "../Checkout/CheckoutScheduler.h"   // Team 3: queues, escalation, assignment
#include "../Product/ProductOperations.h"    // Team 2: add/remove/update/restock/find
#include "../Transactions/UndoService.h"     // Team 2: undo last transaction
#include "../Events/EventExecutor.h"         // Team 1: event -> manager function

// The simulation engine owns every manager and runs ONE time step at a time.
// The while loop that repeats the steps is in main.cpp.
// It contains NO file parsing, NO product logic and NO queue logic: it only
// decides WHEN each module is called (the order of the five steps of the PDF).
class SimulationEngine {
private:
    // ---- Data (order matters: members below use references to members above) ----
    Utilities util;
    CounterManager counterManager;
    CustomerManager customerManager;
    ProductManager productManager;
    EventManager eventManager;
    TransactionManager transactionManager;
    FileManager fileManager;
    OutputManager outputManager;
    Statistics statistics;

    // ---- Logic modules ----
    CheckoutProcessor checkoutProcessor;
    CheckoutScheduler scheduler;
    ProductOperations productOperations;
    UndoService undoService;
    EventExecutor eventExecutor;

    int currentTime;

    // ---------------- The five steps of one time step ----------------

    // Step 1: finish the services whose FT = t; start a break if Break After is reached.
    void FinishServices(int t) {
        for (int i = 0; i < counterManager.GetTotalCounters(); i++) {
            Counter* c = counterManager.GetCounter(i);
            if (c->GetState() != Counter::Busy || c->GetBusyUntil() != t) continue;

            checkoutProcessor.CompleteService(c, t);   // transaction, done list, counter -> Free
            StartBreakIfNeeded(c, t);
        }
    }

    // The counter takes a break after serving Break After customers. A break-after of 0 means "never".
    void StartBreakIfNeeded(Counter* c, int t) {
        if (c->GetBreakAfter() <= 0 || c->GetBreakDuration() <= 0) return;
        if (c->GetServedSinceBreak() < c->GetBreakAfter()) return;
        c->SetState(Counter::OnBreak);
        c->SetBreakEndTime(t + c->GetBreakDuration());
        c->SetServedSinceBreak(0);
    }

    // Step 2: end the breaks whose end time = t, open the counters whose Open Time = t.
    void EndBreaksAndOpenCounters(int t) {
        for (int i = 0; i < counterManager.GetTotalCounters(); i++) {
            Counter* c = counterManager.GetCounter(i);
            if (c->GetState() == Counter::OnBreak && c->GetBreakEndTime() <= t)
                c->SetState(Counter::Free);
            else if (c->GetState() == Counter::NotOpen && c->GetOpenTime() <= t)
                c->SetState(Counter::Free);
        }
        // Regular customers that arrived before any counter was open can now join a queue.
        scheduler.FlushPending();
    }

    // Step 3: execute all events with TS = t, in the order of the input file.
    void ExecuteEvents(int t) {
        while (eventManager.hasEventAt(t)) {
            Event* e = eventManager.getNextEventAt(t);
            eventExecutor.Execute(e, t);
            delete e;                       // an executed event is never needed again
        }
    }

public:
    SimulationEngine()
        : checkoutProcessor(productManager, customerManager, transactionManager, util),
        scheduler(counterManager, customerManager, checkoutProcessor, util),
        productOperations(productManager, outputManager),
        undoService(productManager, customerManager, transactionManager, outputManager),
        eventExecutor(customerManager, productManager, scheduler, productOperations,
            undoService, outputManager),
        currentTime(0) {
    }

    SimulationEngine(const SimulationEngine&) = delete;
    SimulationEngine& operator=(const SimulationEngine&) = delete;

    // ---------------- Loading (checkpoint 1) ----------------
    bool LoadInput(const string& fileName) {
        return fileManager.load(fileName, util, counterManager, productManager, eventManager);
    }

    // Prints everything that was loaded (to check the loading).
    void PrintLoadedData() const {
        cout << "\nPAY=" << util.PAY << " BAG=" << util.BAG << " PE=" << util.PE
            << " PS=" << util.PS << " AutoE=" << util.AutoE << endl;
        cout << "\nCounters (" << counterManager.GetTotalCounters() << "):" << endl;
        counterManager.DisplayAllCounterStatus();
        cout << "\nProducts (" << productManager.GetTotalNoProducts() << "), sorted by ID:" << endl;
        productManager.DisplayProductCatalogue();
        cout << endl;
        eventManager.printAll(cout);
    }

    // ---------------- Simulation (checkpoint 2) ----------------

    // One time step, in the exact order required by the PDF.
    void Step(int t) {
        currentTime = t;
        FinishServices(t);                 // 1. finish services
        EndBreaksAndOpenCounters(t);       // 2. end breaks / open counters
        ExecuteEvents(t);                  // 3. events of this timestamp
        scheduler.AutoEscalate(t);         // 4. automatic escalation
        scheduler.AssignCounters(t);       // 5. assign counters (Express customers first)
    }

    // The simulation ends when all events are executed and nobody is waiting or in service.
    bool IsFinished() const {
        if (!eventManager.isEmpty()) return false;
        if (scheduler.HasWaiting()) return false;
        for (int i = 0; i < counterManager.GetTotalCounters(); i++)
            if (counterManager.GetCounter(i)->GetState() == Counter::Busy) return false;
        return true;
    }

    // Writes the output file (call after the time-step loop in main has finished).
    bool WriteOutput(const string& fileName) {
        statistics.Compute(customerManager, counterManager, transactionManager, productManager);
        return outputManager.WriteFile(fileName, customerManager, statistics);
    }

    // Interactive mode: prints the whole system, then waits for Enter.
    void ShowSnapshot(int t) {
        SnapshotPrinter::Print(cout, t, counterManager, customerManager, productManager, transactionManager, scheduler);
        cin.get();                         // wait for Enter
    }

    int GetCurrentTime() const { return currentTime; }
};