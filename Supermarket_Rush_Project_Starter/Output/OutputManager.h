#pragma once
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

#include "../DataStructures/Queue.h"
#include "../DataStructures/DynamicArray.h"
#include "../DataStructures/Sorter.h"
#include "../Costumers/Costumer_Manager.h"
#include "../Statistics/Statistics.h"

// Collects the text produced during the simulation (operations log, sort
// reports) and writes the whole output file at the end.
//
// Output file order (see the PDF):
//   1. customer lines   2. operations log   3. sort reports   4. statistics
class OutputManager {
private:
    LinkedQueue<string> operationsLog;   // one line per product / undo event
    LinkedQueue<string> sortReportLines; // header + one line per product, per Sort event

    // Order of the customer lines: FT, then number of items, then ID.
    static bool CustomerBefore(Customer* a, Customer* b) {
        if (a->GetFinishTime() != b->GetFinishTime()) return a->GetFinishTime() < b->GetFinishTime();
        if (a->GetAcceptedItems() != b->GetAcceptedItems()) return a->GetAcceptedItems() < b->GetAcceptedItems();
        return a->GetID() < b->GetID();
    }

    // Part 1: one line per served customer, sorted.
    // We copy only the POINTERS of the done customers into an array and sort that
    // array: the customers themselves are never copied or moved.
    void WriteCustomerLines(ostream& out, CustomerManager& customers) const {
        DynamicArray<Customer*> served;
        customers.GetDoneList().forEach([&](Customer* c) { served.pushBack(c); });

        if (served.getSize() > 1)
            Sorter<Customer*>::mergeSort(&served[0], served.getSize(), CustomerBefore); // O(n log n)

        out << "FT ID CT WT ST ITEMS TOTAL STATUS" << endl;
        for (int i = 0; i < served.getSize(); i++) {
            Customer* c = served[i];
            out << c->GetFinishTime() << ' ' << c->GetID() << ' ' << c->GetCheckInTime() << ' '
                << c->GetWaitTime() << ' ' << c->GetServiceTime() << ' ' << c->GetAcceptedItems() << ' '
                << c->GetBillTotal() << ' ' << (c->IsUndone() ? "UNDONE" : "OK") << endl;
        }
    }

public:
    OutputManager() {}
    OutputManager(const OutputManager&) = delete;
    OutputManager& operator=(const OutputManager&) = delete;

    // ---- Called while the simulation runs ----
    void LogOperation(const string& line) { operationsLog.enqueue(line); }
    void AddSortLine(const string& line) { sortReportLines.enqueue(line); }

    // ---- Called once at the end ----
    // Returns false if the file cannot be created.
    bool WriteFile(const string& fileName, CustomerManager& customers, const Statistics& stats) const {
        ofstream out(fileName);
        if (!out.is_open()) {
            cout << "Error: cannot create output file \"" << fileName << "\"" << endl;
            return false;
        }

        WriteCustomerLines(out, customers);

        out << "--- Operations Log ---" << endl;
        operationsLog.forEach([&](const string& line) { out << line << endl; });

        // Each report already starts with its own "--- Sort Report ..." header line.
        sortReportLines.forEach([&](const string& line) { out << line << endl; });

        stats.Print(out);

        out.close();
        return true;
    }
};