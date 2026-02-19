#pragma once

#include <iostream>
#include <string>

#include "QueueNode.hpp"

using std::string;

using std::cin;
using std::cout;
using std::endl;

class Queue
{
public: // Member functions
	Queue(); // new (empty)
	Queue(const Queue& other); // deep copy constructor
	~Queue(); // deconstructor

	bool enqueue(const Data& newData); // insert
	Data dequeue(); // delete

	Data peek() const;
	void printQueue() const;
	bool isEmpty() const;

private:
	QueueNode* pHead,
		* pTail;

	void printQueue(QueueNode* pCur) const;
	void destroyQueue();
};

