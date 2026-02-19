#pragma once

#include <string>

class Node
{
protected:
    std::string mData;
    Node* mpLeft;
    Node* mpRight;

public:
    Node(const std::string& data);
    virtual ~Node(); // destructor - virtual

    // setters
    void setData(const std::string& data);
    void setLeftPtr(Node* pLeft);
    void setRightPtr(Node* pRight);

    // getters
    std::string getData() const;
    Node*& getLeftPtr();
    Node*& getRightPtr();

    virtual void printData() = 0; // pure virtual function
};
