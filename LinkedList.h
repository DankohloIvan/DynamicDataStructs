#pragma once

#include <iostream>

struct Node {
	int data_;
	Node* next_;
	Node* prev_;
	Node(int data) : data_(data), next_(nullptr), prev_(nullptr) {};
};

class LinkedList {
private:
	Node* head;
	Node* tail;

public:
	LinkedList();
	~LinkedList();

	void AddToHead(int data);
	void AddToTail(int data);
	void DeleteFromHead();
	void DeleteFromTail();
	void DeleteAll();
	void Show();

	void InsertAt(int pos, int data);
	void DeleteAt(int pos);
	int Find(int data);
	int FindAndReplace(int oldData, int newData);
	void Reverse();

	LinkedList* copy() const;
	LinkedList* operator+(const LinkedList& other) const;
	LinkedList* operator*(const LinkedList& other) const;
	bool contains(int data) const;
};