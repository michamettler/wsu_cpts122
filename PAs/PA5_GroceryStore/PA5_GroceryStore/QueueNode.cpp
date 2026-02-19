#include "QueueNode.hpp"

QueueNode::QueueNode()
{
	this->pData = nullptr;
	this->pNext = nullptr;
}

QueueNode::QueueNode(const Data& data)
{
	this->pData = new Data(data);
	this->pNext = nullptr;
}

QueueNode::~QueueNode()
{
	delete pData;
	pData = nullptr;
}

QueueNode* QueueNode::getPNext() const
{
	return this->pNext;
}

void QueueNode::setPNext(QueueNode* next)
{
	this->pNext = next;
}

const Data& QueueNode::getData() const
{
	return *pData;
}

void QueueNode::setData(const Data& newData)
{
	if (pData) {
		*pData = newData;
	}
	else {
		pData = new Data(newData);
	}
}
