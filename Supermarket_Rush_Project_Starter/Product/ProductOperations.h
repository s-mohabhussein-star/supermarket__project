#pragma once
#include <string>
#include <sstream>
using namespace std;

#include "ProductManager.h"
#include "../Output/OutputManager.h"

// Product events (A, D, M, R, F, G, O). Each operation:
//   1. validates its input,
//   2. calls ProductManager only if the input is valid,
//   3. writes ONE line to the operations log (success or rejection + reason),
//   4. returns true on success / false on rejection.
// It never touches customers or queues, so it can be tested alone.
//
// Log format:  [t=5] ADD 106 Cheese -> OK
//              [t=5] ADD 106 Cheese -> REJECTED (product ID already exists)
class ProductOperations {
private:
    ProductManager& products;
    OutputManager& output;

    // Builds "[t=..] " + text and sends it to the operations log.
    void Log(int t, const string& text) {
        output.LogOperation("[t=" + to_string(t) + "] " + text);
    }

    void Reject(int t, const string& what, const string& reason) {
        Log(t, what + " -> REJECTED (" + reason + ")");
    }

public:
    ProductOperations(ProductManager& pm, OutputManager& om) : products(pm), output(om) {}

    ProductOperations(const ProductOperations&) = delete;
    ProductOperations& operator=(const ProductOperations&) = delete;

    // ---- Add: O(log n) search + O(n) shifting inside the sorted array ----
    // The Product constructor silently ignores negative values, so the values
    // are validated HERE, before a Product object is ever created.
    bool Add(int t, int pid, const string& name, const string& category, int price, int stock) {
        string what = "ADD " + to_string(pid) + " " + name;

        if (pid <= 0) { Reject(t, what, "invalid product ID"); return false; }
        if (products.GetProductByID(pid) != nullptr)
        {
            Reject(t, what, "product ID already exists"); return false;
        }
        if (name.empty() || category.empty())
        {
            Reject(t, what, "name or category is empty"); return false;
        }
        if (price <= 0) { Reject(t, what, "invalid price (must be positive)"); return false; }
        if (stock < 0) { Reject(t, what, "invalid stock (negative)"); return false; }

        Product* p = new Product(pid, name, category, price, stock);
        if (!products.AddProduct(p)) {          // e.g. catalogue is full
            delete p;
            Reject(t, what, "catalogue is full");
            return false;
        }
        Log(t, what + " -> OK");
        return true;
    }

    // ---- Remove: the product and its remaining stock are deleted ----
    // Waiting customers keep only product IDs, so their lines for this product
    // are rejected later when the service starts (lookup returns nullptr).
    bool Remove(int t, int pid) {
        string what = "REMOVE " + to_string(pid);
        Product* p = products.GetProductByID(pid);
        if (p == nullptr) { Reject(t, what, "product ID does not exist"); return false; }

        string name = p->getName();             // read before the product is deleted
        int lostStock = p->getStock();
        products.RemoveProduct(pid);
        Log(t, "REMOVE " + to_string(pid) + " " + name + " -> OK (" + to_string(lostStock) + " units discarded)");
        return true;
    }

    // ---- Update: sets NEW price and NEW stock (not increments) ----
    bool Update(int t, int pid, int price, int stock) {
        string what = "UPDATE " + to_string(pid) + " price=" + to_string(price) + " stock=" + to_string(stock);
        Product* p = products.GetProductByID(pid);
        if (p == nullptr) { Reject(t, what, "product ID does not exist"); return false; }
        if (stock < 0) { Reject(t, what, "new stock is negative"); return false; }
        if (price <= 0) { Reject(t, what, "invalid price (must be positive)"); return false; }

        // The event has no name/category, so the existing ones are kept.
        products.UpdateProduct(pid, p->getName(), p->getCategory(), price, stock);
        Log(t, what + " -> OK");
        return true;
    }

    // ---- Restock: adds QTY units ----
    bool Restock(int t, int pid, int qty) {
        string what = "RESTOCK " + to_string(pid) + " +" + to_string(qty);
        Product* p = products.GetProductByID(pid);
        if (p == nullptr) { Reject(t, what, "product ID does not exist"); return false; }
        if (qty <= 0) { Reject(t, what, "quantity must be positive"); return false; }

        products.RestockProduct(pid, qty);
        Log(t, what + " -> OK (stock " + to_string(p->getStock()) + ")");
        return true;
    }

    // ---- Search by ID: O(log n) binary search (the most frequent search) ----
    bool FindByID(int t, int pid) {
        string what = "FIND ID " + to_string(pid);
        Product* p = products.GetProductByID(pid);
        if (p == nullptr) { Log(t, what + " -> NOT FOUND"); return false; }
        LogFound(t, what, p);
        return true;
    }

    // ---- Search by exact name: O(n) linear scan (names are not ordered) ----
    bool FindByName(int t, const string& name) {
        string what = "FIND NAME " + name;
        Product* p = products.GetProductByName(name);
        if (p == nullptr) { Log(t, what + " -> NOT FOUND"); return false; }
        LogFound(t, what, p);
        return true;
    }

    // ---- Sort report: O(n log n) merge sort on a temporary array of POINTERS ----
    // The catalogue itself is untouched. The result goes to the sort-report part
    // of the output file, and one line is added to the operations log.
    void SortReport(int t, char key, char order) {
        string keyName = (key == 'P') ? "price" : "stock";
        string orderName = (order == 'A') ? "ascending" : "descending";

        output.AddSortLine("--- Sort Report (t=" + to_string(t) + "): " + keyName + ", " + orderName + " ---");

        ostringstream text;
        products.SortReport(key, order, text);

        // ProductManager writes one product per line: copy each line to the output.
        string all = text.str();
        size_t start = 0;
        while (start < all.size()) {
            size_t end = all.find('\n', start);
            if (end == string::npos) end = all.size();
            string line = all.substr(start, end - start);
            if (!line.empty() && line[0] == ' ') line.erase(0, 1);   // drop the leading space
            if (!line.empty()) output.AddSortLine(line);
            start = end + 1;
        }
        Log(t, "SORT " + keyName + " " + orderName + " -> OK (" + to_string(products.GetTotalNoProducts()) + " products)");
    }

private:
    void LogFound(int t, const string& what, Product* p) {
        Log(t, what + " -> FOUND " + to_string(p->getID()) + " " + p->getName() + " " + p->getCategory()
            + " price=" + to_string(p->getPrice()) + " stock=" + to_string(p->getStock()));
    }
};