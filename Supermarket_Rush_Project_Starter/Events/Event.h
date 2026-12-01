#pragma once
// =====================================================================
// Event.h -- every event line of the input file as a class
// =====================================================================
// Every event has a type letter and a timestamp (TS). The other values
// depend on the type, so each type is its own class derived from Event.
// The events list stores Event* (base-class pointers), so a single list
// holds all event types (polymorphism).
//
// Checkpoint 1: events only STORE their data (loaded by FileManager).
// Checkpoint 2: add a pure virtual execute(...) to Event and implement
//               it in each derived class.

#include <iostream>
#include <string>
using namespace std;

// ---------------------------------------------------------------------
// Base class
// ---------------------------------------------------------------------
class Event {
protected:
    char type;      // 'C','L','U','A','D','M','R','F','G','O','Z'
    int  timestamp; // the TS column: the time step the event runs at

public:
    Event(char t, int ts) : type(t), timestamp(ts) {}
    virtual ~Event() {}  // virtual so "delete eventPtr" calls the right destructor

    char getType() const { return type; }
    int  getTimestamp() const { return timestamp; }

    // Prints the event in the same layout as the input file.
    // Used to check loading now, and by Interactive mode later.
    virtual void print(ostream& out) const = 0;

    // Checkpoint 2:
    // virtual void execute(SimulationEngine& engine) = 0;
};

// =====================================================================
// Customer events
// =====================================================================

// C TYP TS ID K P1 Q1 ... PK QK  -- a customer checks in
class CheckInEvent : public Event {
private:
    char customerType; // 'R' = Regular, 'E' = Express
    int  customerID;
    int  cartLines;    // K
    int* productIDs;   // productIDs[i] = product ID of cart line i
    int* quantities;   // quantities[i] = quantity of cart line i

public:
    // The arrays are allocated here and filled by FileManager with setLine().
    CheckInEvent(int ts, char custType, int id, int k)
        : Event('C', ts), customerType(custType), customerID(id), cartLines(k)
    {
        productIDs = new int[k];
        quantities = new int[k];
        for (int i = 0; i < k; i++) {
            productIDs[i] = 0;
            quantities[i] = 0;
        }
    }

    ~CheckInEvent() {
        delete[] productIDs;
        delete[] quantities;
    }

    // Copying would make two objects delete the same arrays, so it is
    // disabled (and the rule is SHARE, MOVE, BUT DON'T COPY anyway).
    CheckInEvent(const CheckInEvent&) = delete;
    CheckInEvent& operator=(const CheckInEvent&) = delete;

    void setLine(int index, int productID, int quantity) {
        if (index < 0 || index >= cartLines) return;
        productIDs[index] = productID;
        quantities[index] = quantity;
    }

    char getCustomerType() const { return customerType; }
    int  getCustomerID() const { return customerID; }
    int  getCartLines() const { return cartLines; }
    int  getProductID(int index) const { return productIDs[index]; }
    int  getQuantity(int index) const { return quantities[index]; }

    // Total number of units in the cart (sum of all quantities).
    int getTotalItems() const {
        int total = 0;
        for (int i = 0; i < cartLines; i++) total += quantities[i];
        return total;
    }

    void print(ostream& out) const override {
        out << "C " << customerType << ' ' << timestamp << ' '
            << customerID << ' ' << cartLines;
        for (int i = 0; i < cartLines; i++)
            out << ' ' << productIDs[i] << ' ' << quantities[i];
    }
};

// L TS ID  -- a waiting customer leaves
class LeaveEvent : public Event {
private:
    int customerID;
public:
    LeaveEvent(int ts, int id) : Event('L', ts), customerID(id) {}
    int getCustomerID() const { return customerID; }
    void print(ostream& out) const override {
        out << "L " << timestamp << ' ' << customerID;
    }
};

// U TS ID  -- a waiting Regular customer is escalated to Express
class UrgentEvent : public Event {
private:
    int customerID;
public:
    UrgentEvent(int ts, int id) : Event('U', ts), customerID(id) {}
    int getCustomerID() const { return customerID; }
    void print(ostream& out) const override {
        out << "U " << timestamp << ' ' << customerID;
    }
};

// =====================================================================
// Product events
// =====================================================================

// A TS PID NAME CATEGORY PRICE STOCK  -- add a new product
class AddEvent : public Event {
private:
    int    productID;
    string name;
    string category;
    int    price;
    int    stock;
public:
    AddEvent(int ts, int pid, const string& n, const string& cat, int pr, int st)
        : Event('A', ts), productID(pid), name(n), category(cat), price(pr), stock(st) {}

    int    getProductID() const { return productID; }
    string getName() const { return name; }
    string getCategory() const { return category; }
    int    getPrice() const { return price; }
    int    getStock() const { return stock; }

    void print(ostream& out) const override {
        out << "A " << timestamp << ' ' << productID << ' ' << name << ' '
            << category << ' ' << price << ' ' << stock;
    }
};

// D TS PID  -- delete (remove) a product
class DeleteEvent : public Event {
private:
    int productID;
public:
    DeleteEvent(int ts, int pid) : Event('D', ts), productID(pid) {}
    int getProductID() const { return productID; }
    void print(ostream& out) const override {
        out << "D " << timestamp << ' ' << productID;
    }
};

// M TS PID PRICE STOCK  -- set a new price and stock (new values, not increments)
class UpdateEvent : public Event {
private:
    int productID;
    int newPrice;
    int newStock;
public:
    UpdateEvent(int ts, int pid, int pr, int st)
        : Event('M', ts), productID(pid), newPrice(pr), newStock(st) {}
    int getProductID() const { return productID; }
    int getNewPrice() const { return newPrice; }
    int getNewStock() const { return newStock; }
    void print(ostream& out) const override {
        out << "M " << timestamp << ' ' << productID << ' '
            << newPrice << ' ' << newStock;
    }
};

// R TS PID QTY  -- add QTY units to a product's stock
class RestockEvent : public Event {
private:
    int productID;
    int quantity;
public:
    RestockEvent(int ts, int pid, int qty)
        : Event('R', ts), productID(pid), quantity(qty) {}
    int getProductID() const { return productID; }
    int getQuantity() const { return quantity; }
    void print(ostream& out) const override {
        out << "R " << timestamp << ' ' << productID << ' ' << quantity;
    }
};

// F TS PID  -- find a product by ID
class FindByIDEvent : public Event {
private:
    int productID;
public:
    FindByIDEvent(int ts, int pid) : Event('F', ts), productID(pid) {}
    int getProductID() const { return productID; }
    void print(ostream& out) const override {
        out << "F " << timestamp << ' ' << productID;
    }
};

// G TS NAME  -- find a product by its exact name
class FindByNameEvent : public Event {
private:
    string name;
public:
    FindByNameEvent(int ts, const string& n) : Event('G', ts), name(n) {}
    string getName() const { return name; }
    void print(ostream& out) const override {
        out << "G " << timestamp << ' ' << name;
    }
};

// O TS KEY ORDER  -- sort report
// KEY:   'P' = by price,     'S' = by stock
// ORDER: 'A' = ascending,    'D' = descending
class SortEvent : public Event {
private:
    char key;
    char order;
public:
    SortEvent(int ts, char k, char o) : Event('O', ts), key(k), order(o) {}
    char getKey() const { return key; }
    char getOrder() const { return order; }
    bool byPrice() const { return key == 'P'; }
    bool ascending() const { return order == 'A'; }
    void print(ostream& out) const override {
        out << "O " << timestamp << ' ' << key << ' ' << order;
    }
};

// =====================================================================
// Transaction event
// =====================================================================

// Z TS  -- undo the last transaction
class UndoEvent : public Event {
public:
    UndoEvent(int ts) : Event('Z', ts) {}
    void print(ostream& out) const override {
        out << "Z " << timestamp;
    }
};
