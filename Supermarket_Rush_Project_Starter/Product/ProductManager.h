#pragma once
#include <string>
#include "Product.h"
using namespace std;

// Product class implementation
Product::Product() {
	ID = 0;
	Name = "";
	Category = "";
	Price = 0;
	stock = 0;
}

Product::Product(int id, string name, string category, int price, int stock) {
	ID = id; //checking for duplication will be implemented later
	Name = name;
	Category = category;
	if (price < 0) {
		Price = 0;
	}
	else {
		Price = price;
	}
	if (stock < 0) {
		Stock = 0;
	}
	else {
		Stock = stock;
	}
}
int Product::getID(){
	return ID;
}

string Product::getName() {
	return Name;
}

string Product::getCategory() {
	return Category;
}

int Product::getPrice() {
	return Price;
}

int Product::getStock() {
	return Stock;
}

void Product::setID(int id) {
	ID = id;
}

void Product::setName(string name) {
	Name = name;
}

void Product::setCategory(string category) {
	Category = category;
}

void Product::setPrice(int price) {
	if (price < 0) {
		return;
	}
	else {
		Price = price;
	}
}

void Product::setStock(int stock) {
	if (stock < 0) {
		return;
	}
	else {
		Stock = stock;
	}
}
Product ::~Product() {
	ID = 0;
	Name = "";
	Category = "";
	Price = 0;
	Stock = 0;
}