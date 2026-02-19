#pragma once

#include <iostream>
#include <string>

#include "Data.hpp"

using std::string;

using std::cin;
using std::cout;
using std::endl;

class QueueNode
{
public: // Member functions
	QueueNode(); // new (empty)
	QueueNode(const Data& data); // deep copy constructor
	~QueueNode(); // deconstructor

	QueueNode* getPNext() const;
	void setPNext(QueueNode* next);

	const Data& getData() const;
	void setData(const Data& newData);
private:
	Data* pData; // The memory for Data will need to be allocated on the heap as well!
	QueueNode* pNext;
};


