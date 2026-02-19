#include "Node.hpp"

Node::Node(const std::string& data)
    : mData(data), mpLeft(nullptr), mpRight(nullptr)
{
}

Node::~Node()
{
    // derived classes will handle own cleanup
}

void Node::setData(const std::string& data)
{
    mData = data;
}

void Node::setLeftPtr(Node* pLeft)
{
    mpLeft = pLeft;
}

void Node::setRightPtr(Node* pRight)
{
    mpRight = pRight;
}

std::string Node::getData() const
{
    return mData;
}

Node*& Node::getLeftPtr()
{
    return mpLeft;
}

Node*& Node::getRightPtr()
{
    return mpRight;
}