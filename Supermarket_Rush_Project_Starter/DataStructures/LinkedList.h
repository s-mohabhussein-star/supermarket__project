#pragma once
#include "Node .h"

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int count;

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    ~LinkedList() {
        clear();
    }

    bool isEmpty() const {
        return count == 0;
    }

    int getSize() const {
        return count;
    }

    Node<T>* getHead() const {
        return head;
    }

    Node<T>* getTail() const {
        return tail;
    }

    void insertFront(T val) {
        Node<T>* newNode = new Node<T>(val);
        if (isEmpty()) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head = newNode;
        }
        count++;
    }

    void insertEnd(T val) {
        Node<T>* newNode = new Node<T>(val);
        if (isEmpty()) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    // Remove first occurrence of val while preserving order.
    // Handles empty list, single-element list, head, middle, and tail safely.
    bool remove(T val) {
        if (isEmpty()) return false;

        Node<T>* curr = head;
        Node<T>* prev = nullptr;

        while (curr != nullptr) {
            if (curr->data == val) {
                if (prev == nullptr) {
                    head = curr->next;
                    if (head == nullptr) {
                        tail = nullptr;
                    }
                } else {
                    prev->next = curr->next;
                    if (curr == tail) {
                        tail = prev;
                    }
                }
                delete curr;
                count--;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    bool find(T val) const {
        Node<T>* curr = head;
        while (curr != nullptr) {
            if (curr->data == val) return true;
            curr = curr->next;
        }
        return false;
    }

    // Calls f(element) for every element, head to tail. O(n)
    template <typename F>
    void forEach(F f) const {
        for (Node<T>* cur = head; cur != nullptr; cur = cur->next) {
            f(cur->data);
        }
    }

    void clear() {
        Node<T>* curr = head;
        while (curr != nullptr) {
            Node<T>* temp = curr;
            curr = curr->next;
            delete temp;
        }
        head = tail = nullptr;
        count = 0;
    }
};
