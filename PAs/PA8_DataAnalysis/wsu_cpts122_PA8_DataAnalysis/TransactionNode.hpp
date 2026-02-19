#pragma once

#include "Node.hpp"
#include <iostream>

class TransactionNode : public Node
{
private:
    int mUnits;

public:
    // invoke class Node's constructor
    TransactionNode(const std::string& data, int units) : Node(data), mUnits(units) { };
    ~TransactionNode(); // destructor

    // setters
    void setUnits(int units);

    //getters
    int getUnits() const;

    void printData() override; // overrides the pure virtual function in class Node
};