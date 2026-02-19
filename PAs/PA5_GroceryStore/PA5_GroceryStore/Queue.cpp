#include "Queue.hpp"

Queue::Queue()
{
	this->pHead = this->pTail = nullptr; // empty queue
}

Queue::Queue(const Queue& other) // copy
{
	this->pHead = this->pTail = nullptr; 

	QueueNode* pCur = other.pHead;
	while (pCur != nullptr)	{
		enqueue(pCur->getData());
		pCur = pCur->getPNext();
	}
}

Queue::~Queue()
{
	destroyQueue();
}

bool Queue::enqueue(const Data& newData)
{
	QueueNode* pMem = new QueueNode(newData); // constructor for Node gets called here w/ new
	bool success = false;

	if (pMem != nullptr) {
		// allocated space on heap successfully
		if (this->pHead == nullptr)	{
			// empty Q
			this->pHead = this->pTail = pMem;
		}
		else {
			// the Q is not empty
			this->pTail->setPNext(pMem);
			this->pTail = pMem;
		}

		success = true;
	}

	return success;
}

// precond: queue must not be empty
Data Queue::dequeue()
{
	Data data = this->pHead->getData();
	QueueNode* pTemp = this->pHead; // pTemp refers to the node to delete

	if (this->pHead == this->pTail)	{
		// one node in quueue
		this->pTail = nullptr;
	}

	this->pHead = this->pHead->getPNext();

	delete pTemp; // invoke the destructor for the object that's removed - Node's destructor

	return data;
}

bool Queue::isEmpty() const
{
	return this->pHead == nullptr && this->pTail == nullptr;
}

void Queue::destroyQueue()
{
	while (!isEmpty()) {
		dequeue();
	}
}

// precond: queue must not be empty
Data Queue::peek() const
{
	return this->pHead->getData();
}

void Queue::printQueue() const
{
	if (isEmpty()) {
		cout << "Queue is empty" << endl;
	}
	else {
		cout << "Queue contents:" << endl;
		printQueue(this->pHead);
	}
}

void Queue::printQueue(QueueNode* pCur) const
{
	if (pCur != nullptr) {
		cout << "Customer No: " << pCur->getData().getCustomerNumber() << ", "
			<< "Service Time: " << pCur->getData().getServiceTime() << ", "
			<< "Total Time: " << pCur->getData().getTotalTime()
			<< endl;
		printQueue(pCur->getPNext());
	}
}
