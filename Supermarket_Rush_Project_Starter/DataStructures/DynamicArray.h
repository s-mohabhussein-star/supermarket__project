#pragma once

template <typename T>
class DynamicArray {
private:
    T* data;
    int capacity;
    int size;

    // Doubles the array capacity when full
    void resize() {
        capacity *= 2;
        T* newData = new T[capacity];
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }

public:
    DynamicArray(int initialCapacity = 10) {
        if (initialCapacity < 1) initialCapacity = 1;
        capacity = initialCapacity;
        size = 0;
        data = new T[capacity];
    }

    ~DynamicArray() {
        delete[] data;
    }

    // The class owns a raw array, so copying would double-delete it.
    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    // Adds an element to the end of the array. O(1) amortized
    void pushBack(T val) {
        if (size == capacity) resize();
        data[size++] = val;
    }

    // Inserts at index (0..size), shifting the rest right. O(n)
    bool insertAt(int index, T val) {
        if (index < 0 || index > size) return false;
        if (size == capacity) resize();
        for (int i = size; i > index; i--) data[i] = data[i - 1];
        data[index] = val;
        size++;
        return true;
    }

    // Removes the element at index, shifting the rest left. O(n)
    bool removeAt(int index) {
        if (index < 0 || index >= size) return false;
        for (int i = index; i < size - 1; i++) data[i] = data[i + 1];
        size--;
        return true;
    }

    bool get(int index, T& outVal) const {
        if (index < 0 || index >= size) return false;
        outVal = data[index];
        return true;
    }

    T& operator[](int index) { return data[index]; }
    const T& operator[](int index) const { return data[index]; }

    int getSize() const { return size; }
    bool isEmpty() const { return size == 0; }

    // Removes all elements (keeps the memory). O(1)
    void clear() { size = 0; }
};