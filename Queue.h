#pragma once

#include <iostream>

template <typename T>
struct Node {
    T data;
    Node<T>* prev;
    Node<T>* next;

    Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
};

template <typename T>
class Queue {
private:
    Node<T>* front;
    Node<T>* back;
    int size;

public:
    Queue() : front(nullptr), back(nullptr), size(0) {}

    ~Queue() {
        clear();
    }

    void add(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        if (isEmpty()) {
            front = back = newNode;
        }
        else {
            back->next = newNode;
            newNode->prev = back;
            back = newNode;
        }
        size++;
    }

    void remove() {
        if (isEmpty()) {
            std::cerr << "Queue is empty!\n";
            return;
        }

        Node<T>* temp = front;
        front = front->next;

        if (front) {
            front->prev = nullptr;
        }
        else {
            back = nullptr;
        }

        delete temp;
        size--;
    }

    T& peek() {
        if (isEmpty()) {
            return front->data;
        }
    }

    bool isEmpty() {
        return size == 0;
    }

    int getSize() {
        return size;
    }

    void clear() {
        while (!isEmpty()) {
            remove();
        }
    }

    void print() {
        Node<T>* current = front;
        while (current) {
            std::cout << current->data << " ";
            current = current->next;
        }
        std::cout << "\n";
    }
};
