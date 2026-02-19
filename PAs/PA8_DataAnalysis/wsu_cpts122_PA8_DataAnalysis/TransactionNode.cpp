#include "TransactionNode.hpp"

TransactionNode::~TransactionNode()
{
    // nothing
}

void TransactionNode::setUnits(int units)
{
    mUnits = units;
}

int TransactionNode::getUnits() const
{
    return mUnits;
}

void TransactionNode::printData()
{
    std::cout << mData << " " << mUnits << std::endl;
}