#include "LinkedList.h"

LinkedList::LinkedList() : head(nullptr), tail(nullptr) {}

LinkedList::~LinkedList() {
	DeleteAll();
}

void LinkedList::AddToHead(int data) {
	Node* node = new Node(data);
	if (!head) {
		head = tail = node;
	}
	else {
		node->next_ = head;
		head->prev_ = node;
		head = node;
	}
}

void LinkedList::AddToTail(int data) {
	Node* node = new Node(data);
	if (!tail) {
		head = tail = node;
	}
	else {
		tail->next_ = node;
		node->prev_ = tail;
		tail = node;
	}
}

void LinkedList::DeleteFromHead() {
	if (!head) {
		return;
	}

	Node* temp = head;
	if (head == tail) {
		head = tail = nullptr;
	}
	else {
		head = head->next_;
		head->prev_ = nullptr;
	}
	delete temp;
}

void LinkedList::DeleteFromTail() {
	if (!tail) {
		return;
	}

	Node* temp = tail;
	if (head == tail) {
		head = tail = nullptr;
	}
	else {
		tail = tail->prev_;
		tail->next_ = nullptr;
	}
	delete temp;
}

void LinkedList::DeleteAll() {
	while (head) {
		DeleteFromHead();
	}
}

void LinkedList::Show() {
	Node* current = head;
	while (current) {
		std::cout << current->data_ << ' ';
		current = current->next_;
	}
}

void LinkedList::InsertAt(int pos, int data) {
	if (pos <= 0) {
		AddToHead(data);
		return;
	}

	Node* current = head;
	int index = 0;

	while (current && index < pos) {
		current = current->next_;
		index++;
	}

	if (!current) {
		AddToTail(data);
		return;
	}

	Node* node = new Node(data);
	node->next_ = current;
	node->prev_ = current->prev_;

	if (current->prev_) {
		current->prev_->next_ = node;
	}
	else {
		head = node;
	}

	current->prev_ = node;
}

void LinkedList::DeleteAt(int pos) {
	if (!head) return;
	if (pos == 0) {
		DeleteFromHead();
		return;
	}

	Node* current = head;
	int index = 0;

	while (current && index < pos) {
		current = current->next_;
		index++;
	}

	if (!current) {
		return;
	}

	if (current->prev_) {
		current->prev_->next_ = current->next_;
	}
	else {
		head = current->next_;
	}

	if (current->next_) {
		current->next_->prev_ = current->prev_;
	}
	else {
		tail = current->prev_;
	}

	delete current;
}

int LinkedList::Find(int data) {
	Node* current = head;
	int index = 0;
	while (current) {
		if (current->data_ == data)
			return index;
		current = current->next_;
		index++;
	}
	return -1;
}

int LinkedList::FindAndReplace(int oldData, int newData) {
	Node* current = head;
	int count = 0;

	while (current) {
		if (current->data_ == oldData) {
			current->data_ = newData;
			count++;
		}
		current = current->next_;
	}

	if (count > 0)
	{
		return count;
	}
	else
	{
		return -1;
	}
}

void LinkedList::Reverse() {
	Node* current = head;
	Node* temp = nullptr;

	while (current) {
		temp = current->prev_;
		current->prev_ = current->next_;
		current->next_ = temp;
		current = current->prev_;
	}

	if (temp) {
		temp = temp->prev_;
		head = temp;
	}

	tail = head;
	while (tail && tail->next_) {
		tail = tail->next_;
	}
}

LinkedList* LinkedList::copy() const
{
	LinkedList* copy = new LinkedList();
	Node* current = head;
	while (current) {
		copy->AddToTail(current->data_);
		current = current->next_;
	}
	return copy;
}

LinkedList* LinkedList::operator+(const LinkedList& other) const {
	LinkedList* result = this->copy();
	Node* current = other.head;
	while (current) {
		result->AddToTail(current->data_);
		current = current->next_;
	}
	return result;
}

LinkedList* LinkedList::operator*(const LinkedList& other) const {
	LinkedList* result = new LinkedList();
	Node* current = this->head;

	while (current) {
		if (other.contains(current->data_) && !result->contains(current->data_)) {
			result->AddToTail(current->data_);
		}
		current = current->next_;
	}
	return result;
}

bool LinkedList::contains(int data) const {
	Node* current = head;
	while (current) {
		if (current->data_ == data) {
			return true;
		}
		current = current->next_;
	}
	return false;
}