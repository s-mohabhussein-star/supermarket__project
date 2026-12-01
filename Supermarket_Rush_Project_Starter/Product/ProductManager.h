#pragma once
#include <iostream>
#include <string>
using namespace std;
#include "Product.h"
#include "../DataStructures/DynamicArray.h"

// =====================================================================
// ProductManager -- the product catalogue
// =====================================================================
// ProductCatalogue (DynamicArray<Product*>) kept SORTED BY ID.
//   - Search by ID is the most frequent operation (every cart line, every
//     product event). Binary search on the sorted array: O(log n).
//   - Add / Remove are rarer: find the place with binary search, then
//     shift elements: O(n).
//   - Search by name: linear O(n) (names are not sorted).
//   - Sort report: copy the POINTERS into a temporary array and sort that
//     with Sorter (quick sort). The products and the catalogue are untouched
//     (SHARE, MOVE, BUT DON'T COPY).
// The manager owns the products: it deletes them on Remove and at the end.

class ProductManager {
private:
	DynamicArray<Product*> ProductCatalogue;

	// Returns the index of the product with this ID, or -1.
	// If not found, insertPos is where it would have to be inserted.
	int BinarySearch(int id, int& insertPos) const {
		int low = 0, high = ProductCatalogue.getSize() - 1;
		while (low <= high) {
			int mid = low + (high - low) / 2;
			int midID = ProductCatalogue[mid]->getID();
			if (midID == id) { insertPos = mid; return mid; }
			if (midID < id) low = mid + 1;
			else high = mid - 1;
		}
		insertPos = low;
		return -1;
	}

public:
	ProductManager() {}

	~ProductManager() {
		for (int i = 0; i < ProductCatalogue.getSize(); i++) delete ProductCatalogue[i];
	}

	ProductManager(const ProductManager&) = delete;
	ProductManager& operator=(const ProductManager&) = delete;

	// Inserts in ID order. Returns false (and does not take ownership) if
	// the ID already exists. O(n)
	bool AddProduct(Product* p) {
		if (p == nullptr) return false;
		int pos;
		if (BinarySearch(p->getID(), pos) != -1) return false;
		ProductCatalogue.insertAt(pos, p);
		return true;
	}

	// O(log n)
	Product* GetProductByID(int id) const {
		int pos;
		int index = BinarySearch(id, pos);
		return (index == -1) ? nullptr : ProductCatalogue[index];
	}

	// O(n)
	Product* GetProductByName(const string& name) const {
		for (int i = 0; i < ProductCatalogue.getSize(); i++)
			if (ProductCatalogue[i]->getName() == name) return ProductCatalogue[i];
		return nullptr;
	}

	// Removes and deletes the product. Returns false if the ID doesn't exist. O(n)
	bool RemoveProduct(int id) {
		int pos;
		int index = BinarySearch(id, pos);
		if (index == -1) return false;
		delete ProductCatalogue[index];
		ProductCatalogue.removeAt(index);
		return true;
	}

	int GetTotalNoProducts() const { return ProductCatalogue.getSize(); }
	Product* GetProduct(int index) const { return ProductCatalogue[index]; }

	void DisplayProductCatalogue() const {
		for (int i = 0; i < ProductCatalogue.getSize(); i++) {
			Product* p = ProductCatalogue[i];
			cout << "  " << p->getID() << ' ' << p->getName() << ' ' << p->getCategory()
			     << ' ' << p->getPrice() << ' ' << p->getStock() << endl;
		}
	}

	void DisplayLowStock(int threshold) const {
		for (int i = 0; i < ProductCatalogue.getSize(); i++) {
			Product* p = ProductCatalogue[i];
			if (p->getStock() <= threshold)
				cout << "  " << p->getID() << ' ' << p->getName() << " (" << p->getStock() << ")" << endl;
		}
	}

	// Checkpoint 2:
	//   void SortReport(char key, char order, ostream& out) const;  // uses Sorter on a pointer array
};
