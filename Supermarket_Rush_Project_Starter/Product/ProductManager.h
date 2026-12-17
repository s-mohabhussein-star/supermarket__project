#pragma once
#include <iostream>
#include <string>
using namespace std;
#include "Product.h"
#include "../DataStructures/DynamicArray.h"
#include "../DataStructures/Sorter.h"



class ProductManager {
private:
	DynamicArray<Product*> ProductCatalogue;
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

	//adding and removing and finding
	bool AddProduct(Product* p) {
		if (p == nullptr) return false;
		if (p->getID() <= 0) return false;
		if (p->getPrice() < 0 || p->getStock() < 0) return false;
		if (p->getName().empty() || p->getCategory().empty()) return false;
		if (ProductCatalogue.getSize() >= 1000) return false;
		int pos;
		if (BinarySearch(p->getID(), pos) != -1) return false;
		ProductCatalogue.insertAt(pos, p);
		return true;
	}


	Product* GetProductByID(int id) const {
		int pos;
		if (id < 0) return nullptr;
		int index = BinarySearch(id, pos);
		return (index == -1) ? nullptr : ProductCatalogue[index];
	}


	Product* GetProductByName(const string& name) const {
		if (name.empty()) return nullptr;
		for (int i = 0; i < ProductCatalogue.getSize(); i++)
			if (ProductCatalogue[i]->getName() == name) return ProductCatalogue[i];
		return nullptr;
	}

	
	bool RemoveProduct(int id) {
		if (id < 0) return false;
		int pos;
		int index = BinarySearch(id, pos);
		if (index == -1) return false;
		delete ProductCatalogue[index];
		ProductCatalogue.removeAt(index);
		return true;
	}
	
	//updating and restocking
	bool UpdateProduct(int id, const string& name, const string& category, int price, int stock) {
		Product* p = GetProductByID(id);
		if (p == nullptr) return false;
		if (name.empty()) return false;
		if(category.empty()) return false;
		if (price < 0) return false;
		if (stock < 0) return false;
		p->setName(name);
		p->setCategory(category);
		p->setPrice(price);
		p->setStock(stock);
		return true;
	}
	bool RestockProduct(int id, int qty) {
		Product* p = GetProductByID(id);
		if (p == nullptr) return false;
		if (qty <= 0) return false;
		p->increaseStock(qty);
		return true;
	}

	//gets
	int GetTotalNoProducts() const { return ProductCatalogue.getSize(); }
	Product* GetProduct(int index) const { return ProductCatalogue[index]; }
	//display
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

	// ====== START: Norhan's Tasks (Product Sorting ) ======
    static bool cmpPriceAsc(const Product* a, const Product* b) {
        if (a->getPrice() != b->getPrice()) return a->getPrice() < b->getPrice();
        return a->getID() < b->getID();
    }
    static bool cmpPriceDesc(const Product* a, const Product* b) {
        if (a->getPrice() != b->getPrice()) return a->getPrice() > b->getPrice();
        return a->getID() < b->getID();
    }
    static bool cmpStockAsc(const Product* a, const Product* b) {
        if (a->getStock() != b->getStock()) return a->getStock() < b->getStock();
        return a->getID() < b->getID();
    }
    static bool cmpStockDesc(const Product* a, const Product* b) {
        if (a->getStock() != b->getStock()) return a->getStock() > b->getStock();
        return a->getID() < b->getID();
    }

    void SortReport(char key, char order, ostream& out) const {
        int n = ProductCatalogue.getSize();
        if (n == 0) {
            out << "No products in catalogue." << endl;
            return;
        }

        // Copy pointers into a temporary array so ProductCatalogue stays sorted by ID
        Product** tempArr = new Product*[n];
        for (int i = 0; i < n; i++) {
            tempArr[i] = ProductCatalogue[i];
        }

        bool isAsc = (order == 'A' || order == 'a');
        if (key == 'P' || key == 'p') {
            if (isAsc) Sorter<Product*>::mergeSort(tempArr, n, cmpPriceAsc);
            else       Sorter<Product*>::mergeSort(tempArr, n, cmpPriceDesc);
        }
        else if (key == 'S' || key == 's') {
            if (isAsc) Sorter<Product*>::mergeSort(tempArr, n, cmpStockAsc);
            else       Sorter<Product*>::mergeSort(tempArr, n, cmpStockDesc);
        }

        for (int i = 0; i < n; i++) {
            Product* p = tempArr[i];
            out << " " << p->getID() << " " << p->getName() << " " << p->getCategory()
                << " " << p->getPrice() << " " << p->getStock() << endl;
        }

        delete[] tempArr;
    }
    // ====== END: Norhan's Tasks ======
};
