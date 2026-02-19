#include "BSTNode.hpp"

BSTNode::BSTNode()
{
	this->data = "";
	this->pLeft = nullptr;
	this->pRight = nullptr;
}

BSTNode::BSTNode(const string& newData)
{
	this->data = newData;
	this->pLeft = nullptr;
	this->pRight = nullptr;
}

BSTNode::~BSTNode()
{
	// nothing
}

string BSTNode::getData() const
{
	return this->data;
}

void BSTNode::setData(const string& newData)
{
	this->data = newData;
}

BSTNode* BSTNode::getPLeft() const
{
	return this->pLeft;
}

void BSTNode::setPLeft(BSTNode* newPLeft)
{
	this->pLeft = newPLeft;
}

BSTNode* BSTNode::getPRight() const
{
	return this->pRight;
}

void BSTNode::setPRight(BSTNode* newPRight)
{
	this->pRight = newPRight;
}

