#pragma once

#include <iostream>

template <typename T>
struct Node {
    T data;
    Node* prev;
    Node* next;

    Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
};

template <typename T>
class Array {
private:
    Node<T>* head;
    Node<T>* tail;
    int size;
    int count;
    int grow;

    Node<T>* GetNodeAt(int index) const {
        if (index < 0 || index >= count) return nullptr;
        Node<T>* current = head;
        for (int i = 0; i < index; ++i)
            current = current->next;
        return current;
    }

public:
    Array() : head(nullptr), tail(nullptr), size(0), count(0), grow(1) {}
    ~Array() {
        RemoveAll();
    }

    int GetSize() const { return size; }
    int GetCount() const { return count; }

    void SetSize(int newSize, int growBy = 1) {
        if (growBy > 0) {
            grow = growBy;
        }

        if (newSize < count) {
            for (int i = count - 1; i >= newSize; --i) {
                RemoveAt(i);
            }
        }
        else if (newSize > size) {
            for (int i = size; i < newSize; ++i) {
                Node<T>* newNode = new Node<T>(T());
                if (!head) {
                    head = tail = newNode;
                }
                else {
                    tail->next = newNode;
                    newNode->prev = tail;
                    tail = newNode;
                }
            }
            size = newSize;
        }
    }

    int GetUpperBound() const {
        if (count > 0) {
            return count - 1;
        }
        else {
            return -1;
        }
    }

    bool IsEmpty() const {
        return count == 0;
    }

    void FreeExtra() {
        while (size > count) {
            if (!tail) {
                break;
            }
            Node<T>* toDel = tail;
            tail = tail->prev;
            if (tail) {
                tail->next = nullptr;
            }
            else {
                head = nullptr;
            }
            delete toDel;
            --size;
        }
    }

    void RemoveAll() {
        Node<T>* current = head;
        while (current) {
            Node<T>* next = current->next;
            delete current;
            current = next;
        }
        head = tail = nullptr;
        size = count = 0;
    }

    T* GetAt(int index) const {
        Node<T>* node = GetNodeAt(index);
        return node ? &(node->data) : nullptr;
    }

    void SetAt(int index, const T& value) {
        Node<T>* node = GetNodeAt(index);
        if (node)
            node->data = value;
    }

    T& operator[](int index) {
        static T dummy{};
        Node<T>* node = GetNodeAt(index);
        return node ? node->data : dummy;
    }

    const T& operator[](int index) const {
        static T dummy{};
        Node<T>* node = GetNodeAt(index);
        return node ? node->data : dummy;
    }

    void Add(const T& value) {
        if (count == size) {
            SetSize(size + grow, grow);
        }

        Node<T>* node = GetNodeAt(count);
        if (node) {
            node->data = value;
        }
        else {
            Node<T>* newNode = new Node<T>(value);
            if (!head) {
                head = tail = newNode;
            }
            else {
                tail->next = newNode;
                newNode->prev = tail;
                tail = newNode;
            }
            ++size;
        }
        ++count;
    }

    void Append(const Array<T>& other) {
        for (int i = 0; i < other.count; ++i) {
            Add(other[i]);
        }
    }

    Array<T>& operator=(const Array<T>& other) {
        if (this == &other) {
            return *this;
        }
        RemoveAll();
        for (int i = 0; i < other.count; ++i) {
            Add(other[i]);
        }
        return *this;
    }

    T* GetData() const {
        if (count == 0) {
            return nullptr;
        }
        T* data = new T[count];
        Node<T>* current = head;
        for (int i = 0; i < count && current; ++i) {
            data[i] = current->data;
            current = current->next;
        }
        return data;
    }

    void InsertAt(int index, const T& value) {
        if (index < 0) {
            return;
        }
        if (index > count) {
            index = count;
        }

        if (index == count) {
            Add(value);
            return;
        }

        Node<T>* current = GetNodeAt(index);
        if (!current) {
            return;
        }

        Node<T>* newNode = new Node<T>(value);
        newNode->next = current;
        newNode->prev = current->prev;

        if (current->prev) {
            current->prev->next = newNode;
        }
        else {
            head = newNode;
        }

        current->prev = newNode;
        ++count;
        ++size;
    }

    void RemoveAt(int index) {
        Node<T>* node = GetNodeAt(index);
        if (!node) {
            return;
        }

        if (node->prev) {
            node->prev->next = node->next;
        }
        else {
            head = node->next;
        }

        if (node->next) {
            node->next->prev = node->prev;
        }
        else {
            tail = node->prev;
        }

        delete node;
        --count;
        --size;
    }

    void Show() const {
        Node<T>* current = head;
        int index = 0;
        while (current && index < count) {
            std::cout << current->data << " ";
            current = current->next;
            ++index;
        }
    }
};
