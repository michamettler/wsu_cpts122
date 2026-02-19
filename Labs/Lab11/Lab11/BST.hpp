#pragma once

#include "BSTNode.hpp"

#include <iostream>
#include <string>

using std::string;

using std::cin;
using std::cout;
using std::endl;

class BST
{
private:
	BSTNode* pRoot;

	void destroyTree();
	void destroyTree(BSTNode* pCur);

	void insertNode(const string& newData, BSTNode* pCur);

	void inOrderTraversal(BSTNode* pCur);
	void preOrderTraversal(BSTNode* pCur);
	void postOrderTraversal(BSTNode* pCur);
public:
	BST(); // construtor
	~BST(); // deconstructor

	void insertNode(const string& newData);

	void inOrderTraversal();
	void preOrderTraversal();
	void postOrderTraversal();

	bool isEmpty();
};

