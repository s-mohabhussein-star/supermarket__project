#pragma once
// =====================================================================
// FileManager.h -- reads the input file and fills the lists
// =====================================================================



#include <fstream>
#include <iostream>
#include <string>
using namespace std;

#include "../Utilities/Utilities.h"
#include "../Checkout/Counter Manager.h"
#include "../Product/ProductManager.h"
#include "../Events/Event_Manager.h"

class FileManager {
public:
    // Reads the whole input file.
    //   util     <- PAY, BAG, PE, PS, AutoE
    //   counters <- one Counter per counter line, in file order (counter 1 first)
    //   products <- one Product per initial product
    //   events   <- one Event per event line, in file order
    // Returns false if the file can't be opened or its format is wrong.
    bool load(const string& fileName,
              Utilities& util,
              CounterManager& counters,
              ProductManager& products,
              EventManager& events)
    {
        ifstream file(fileName);
        if (!file.is_open()) {
            cout << "Error: cannot open input file \"" << fileName << "\"" << endl;
            return false;
        }

        // Each step stops at the first error, so the message says which part is broken.
        bool ok = readHeader(file, util, counters)
               && readProducts(file, products)
               && readEvents(file, events);

        file.close();
        return ok;
    }

private:
    // Line 1:   N PAY BAG PE PS
    // N lines:  TYP OT BA BD
    // 1 line:   AutoE
    bool readHeader(ifstream& file, Utilities& util, CounterManager& counters) {
        int n;
        if (!(file >> n >> util.PAY >> util.BAG >> util.PE >> util.PS)) {
            cout << "Error: first line must be N PAY BAG PE PS" << endl;
            return false;
        }

        for (int i = 1; i <= n; i++) {
            char typ;
            int openTime, breakAfter, breakDuration;
            if (!(file >> typ >> openTime >> breakAfter >> breakDuration)
                || (typ != 'E' && typ != 'S')) {
                cout << "Error: bad line for counter " << i << endl;
                return false;
            }
            // i is the counter number (used to break ties in checkpoint 2)
            counters.AddCounter(new Counter(i, typ, openTime, breakAfter, breakDuration));
        }

        if (!(file >> util.AutoE)) {
            cout << "Error: missing AutoE value" << endl;
            return false;
        }
        return true;
    }

    // 1 line:   P
    // P lines:  PID NAME CATEGORY PRICE STOCK
    bool readProducts(ifstream& file, ProductManager& products) {
        int p;
        if (!(file >> p)) {
            cout << "Error: missing number of products" << endl;
            return false;
        }

        for (int i = 0; i < p; i++) {
            int id, price, stock;
            string name, category;
            if (!(file >> id >> name >> category >> price >> stock)) {
                cout << "Error: bad line for product number " << i + 1 << endl;
                return false;
            }
            Product* prod = new Product(id, name, category, price, stock);
            if (!products.AddProduct(prod)) {
                // Duplicate ID in the initial list: keep the first one.
                cout << "Warning: duplicate product ID " << id << " ignored" << endl;
                delete prod;
            }
        }
        return true;
    }

    // 1 line:   M
    // M lines:  one event each (already sorted by TS in the file)
    bool readEvents(ifstream& file, EventManager& events) {
        int m;
        if (!(file >> m)) {
            cout << "Error: missing number of events" << endl;
            return false;
        }

        for (int i = 0; i < m; i++) {
            Event* e = readOneEvent(file);
            if (e == nullptr) {
                cout << "Error: bad line for event number " << i + 1 << endl;
                return false;
            }
            // The file is sorted by time, so appending keeps the queue sorted.
            events.addEvent(e);
        }
        return true;
    }

    // Reads the letter, then the values for that event type.
    // Returns nullptr if the line is invalid.
    Event* readOneEvent(ifstream& file) {
        char type;
        int ts;
        if (!(file >> type)) return nullptr;

        switch (type) {
        case 'C': {                     // C TYP TS ID K P1 Q1 ... PK QK
            char custType;
            int id, k;
            if (!(file >> custType >> ts >> id >> k) || k < 0
                || (custType != 'R' && custType != 'E'))
                return nullptr;
            CheckInEvent* e = new CheckInEvent(ts, custType, id, k);
            for (int j = 0; j < k; j++) {
                int pid, qty;
                if (!(file >> pid >> qty)) {
                    delete e;           // don't leak the half-built event
                    return nullptr;
                }
                e->setLine(j, pid, qty);
            }
            return e;
        }
        case 'L': {                     // L TS ID
            int id;
            if (!(file >> ts >> id)) return nullptr;
            return new LeaveEvent(ts, id);
        }
        case 'U': {                     // U TS ID
            int id;
            if (!(file >> ts >> id)) return nullptr;
            return new UrgentEvent(ts, id);
        }
        case 'A': {                     // A TS PID NAME CATEGORY PRICE STOCK
            int pid, price, stock;
            string name, category;
            if (!(file >> ts >> pid >> name >> category >> price >> stock)) return nullptr;
            // Invalid price/stock is NOT rejected here: the Add operation
            // rejects and logs it when the event runs (checkpoint 2).
            return new AddEvent(ts, pid, name, category, price, stock);
        }
        case 'D': {                     // D TS PID
            int pid;
            if (!(file >> ts >> pid)) return nullptr;
            return new DeleteEvent(ts, pid);
        }
        case 'M': {                     // M TS PID PRICE STOCK
            int pid, price, stock;
            if (!(file >> ts >> pid >> price >> stock)) return nullptr;
            return new UpdateEvent(ts, pid, price, stock);
        }
        case 'R': {                     // R TS PID QTY
            int pid, qty;
            if (!(file >> ts >> pid >> qty)) return nullptr;
            return new RestockEvent(ts, pid, qty);
        }
        case 'F': {                     // F TS PID
            int pid;
            if (!(file >> ts >> pid)) return nullptr;
            return new FindByIDEvent(ts, pid);
        }
        case 'G': {                     // G TS NAME
            string name;
            if (!(file >> ts >> name)) return nullptr;
            return new FindByNameEvent(ts, name);
        }
        case 'O': {                     // O TS KEY ORDER
            char key, order;
            if (!(file >> ts >> key >> order)
                || (key != 'P' && key != 'S') || (order != 'A' && order != 'D'))
                return nullptr;
            return new SortEvent(ts, key, order);
        }
        case 'Z': {                     // Z TS
            if (!(file >> ts)) return nullptr;
            return new UndoEvent(ts);
        }
        default:
            cout << "Error: unknown event type '" << type << "'" << endl;
            return nullptr;
        }
    }
};
