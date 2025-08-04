//#include "Queue.h"
//#include "LinkedList.h"
#include "Array.h"

int main() {
	// 1

	/*Queue<int> queue;
	queue.add(1);
	queue.add(2);
	queue.add(3);
	queue.add(4);
	queue.add(5);
	queue.remove();
	queue.print();*/

	// 2

	/*LinkedList list1;
	list1.AddToTail(1);
	list1.AddToTail(2);
	list1.AddToTail(3);
	list1.AddToTail(4);

	LinkedList list2;
	list2.AddToTail(3);
	list2.AddToTail(4);
	list2.AddToTail(5);
	list2.AddToTail(6);

	std::cout << "List 1: ";
	list1.Show();
	std::cout << '\n';
	std::cout << "List 2: ";
	list2.Show();
	std::cout << '\n';
	LinkedList* copy = list1.copy();
	std::cout << "Clone of List 1: ";
	copy->Show();
	std::cout << '\n';
	LinkedList* sum = list1 + list2;
	std::cout << "List 1 + List 2: ";
	sum->Show();
	std::cout << '\n';
	LinkedList* common = list1 * list2;
	std::cout << "List 1 * List 2: ";
	common->Show();
	std::cout << '\n';

	delete copy;
	delete sum;
	delete common;*/

	// 3

	Array<int> arr;

	arr.Add(10);
	arr.Add(20);
	arr.Add(30);

	std::cout << "Array:\n";
	arr.Show();

	std::cout << "\nSet element at index 1 to 99.\n";
	arr.SetAt(1, 22);
	arr.Show();

	std::cout << "\nInsert 77 at index 1.\n";
	arr.InsertAt(1, 33);
	arr.Show();

	std::cout << "\nRemove element at index 2.\n";
	arr.RemoveAt(2);
	arr.Show();

	std::cout << "\nCalling FreeExtra().\n";
	arr.FreeExtra();
	arr.Show();

	std::cout << "\nCalling RemoveAll().\n";
	arr.RemoveAll();
	arr.Show();

	return 0;
}