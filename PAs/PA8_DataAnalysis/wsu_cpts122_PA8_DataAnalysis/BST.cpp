#include "BST.hpp"

BST::BST()
{
    mpRoot = nullptr;
}

BST::~BST()
{
    destroyTree(mpRoot);
}

void BST::setRootPtr(Node* pRoot)
{
    mpRoot = pRoot;
}

Node* BST::getRootPtr() const
{
    return mpRoot;
}

void BST::insert(const std::string& data, int units)
{
    insert(mpRoot, data, units);
}

void BST::insert(Node*& pTree, const std::string& data, int units)
{
    if (pTree == nullptr) {
        pTree = new TransactionNode(data, units);
    }
    else {
        TransactionNode* pCurrent = dynamic_cast<TransactionNode*>(pTree);

        if (units < pCurrent->getUnits()) {
            // left
            insert(pTree->getLeftPtr(), data, units);
        }
        else {
            // right
            insert(pTree->getRightPtr(), data, units);
        }
    }
}

void BST::inOrderTraversal()
{
    inOrderTraversal(mpRoot);
}

void BST::inOrderTraversal(Node* pTree)
{
    if (pTree != nullptr) {
        inOrderTraversal(pTree->getLeftPtr());
        pTree->printData();
        inOrderTraversal(pTree->getRightPtr());
    }
}

TransactionNode& BST::findSmallest()
{
    Node* pCurrent = mpRoot;

    while (pCurrent->getLeftPtr() != nullptr) {
        pCurrent = pCurrent->getLeftPtr();
    }

    return *dynamic_cast<TransactionNode*>(pCurrent);
}

TransactionNode& BST::findLargest()
{
    Node* pCurrent = mpRoot;

    while (pCurrent->getRightPtr() != nullptr) {
        pCurrent = pCurrent->getRightPtr();
    }

    return *dynamic_cast<TransactionNode*>(pCurrent);
}

void BST::destroyTree(Node* pTree)
{
    if (pTree != nullptr)
    {
        destroyTree(pTree->getLeftPtr());
        destroyTree(pTree->getRightPtr());
        delete pTree;
    }
}