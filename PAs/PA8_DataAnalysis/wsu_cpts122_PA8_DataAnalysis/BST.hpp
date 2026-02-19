#pragma once

#include "Node.hpp"
#include "TransactionNode.hpp"
#include <iostream>

class BST
{
private:
    Node* mpRoot;

    void destroyTree(Node* pTree);
    void insert(Node*& pTree, const std::string& data, int units);
    void inOrderTraversal(Node* pTree);

public:
    BST();
    ~BST();

    // setters
    void setRootPtr(Node* pRoot);

    // getters
    Node* getRootPtr() const;

    void insert(const std::string& data, int units);

    void inOrderTraversal();

    TransactionNode& findSmallest();
    TransactionNode& findLargest();
};

