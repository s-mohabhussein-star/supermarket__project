#pragma once
#include <string>
#include "Product.h"
using namespace std;


class ProductManager {
private:
	DynamicArray<Product*> ProductCatalogue;
	int NextProductID;
public:
	ProductManager();
	~ProductManager();

	//operations
	//creation and searching
	Product* CreateProduct(const string& name, const string& category, int price, int stock);
	Product* GetProductByID(int id) const;
	Product* GetProductByName(const string& name) const;

	//Updating
	void UpdateProduct(int id, const string& name, const string& category, int price, int stock);
	void UpdateIventory(int id, int quantity); //exclusive to updating stock after specifying product by ID

	//Retrieving
	int GetTotalNoProducts();
	Product* GetProduct(int index) const;

	//Display
	void DisplayProductCatalogue() const;
	void DisplayProductByCategory(const string& category) const;
	void DisplayLowStock(int Threshold) const;

};