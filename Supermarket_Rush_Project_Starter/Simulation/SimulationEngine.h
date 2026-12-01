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

// =====================================================================
// SimulationEngine -- owns every manager and runs the simulation
// =====================================================================
// Each part of the program lives in its own module:
//   FileManager        reads the input file
//   CounterManager     counters and their queues
//   CustomerManager    customers, Express queue, done list
//   ProductManager     product catalogue
//   EventManager       events not executed yet
//   TransactionManager transaction history (Undo)
// The engine connects them. No global variables: everything is a member.

class SimulationEngine {
private:
	Utilities util;
	CounterManager counterManager;
	CustomerManager customerManager;
	ProductManager productManager;
	EventManager eventManager;
	TransactionManager transactionManager;
	FileManager fileManager;

	int currentTime;            // current time step
	int autoEscalatedCount;     // statistics: customers escalated automatically

public:
	SimulationEngine() : currentTime(0), autoEscalatedCount(0) {}

	SimulationEngine(const SimulationEngine&) = delete;
	SimulationEngine& operator=(const SimulationEngine&) = delete;

	// Checkpoint 1: load counters, products and events from the input file.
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

	int GetCurrentTime() const { return currentTime; }

	// Checkpoint 2:
	//   void Run(bool interactive);   // the main time-step loop
	//   void WriteOutputFile(const string& fileName);
};
