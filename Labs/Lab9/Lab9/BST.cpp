#include "BST.hpp"

BST::BST()
{
	pRoot = nullptr;
}

BST::~BST()
{
	destroyTree();
}

void BST::insertNode(const string& newData, BSTNode* pCur)
{
	if (this->pRoot == nullptr) // is the tree empty?
	{
		// inserting into an empty tree
		this->pRoot = new BSTNode(newData);
	}
	else if (newData < pCur->getData())
	{
		// go down left subtree
		if (pCur->getPLeft() == nullptr)
		{
			// insert into the left tree now
			pCur->setPLeft(new BSTNode(newData));
		}
		else
		{
			insertNode(newData, pCur->getPLeft());
		}
	}
	else if (newData > pCur->getData()) // check to go down right subtree
	{
		if (pCur->getPRight() == nullptr)
		{
			// insert immediately
			pCur->setPRight(new BSTNode(newData));
		}
		else
		{
			insertNode(newData, pCur->getPRight());
		}
	}
	else
	{
		cout << "duplicate item " << endl;
	}
}

void BST::insertNode(const string& newData)
{
	insertNode(newData, this->pRoot);
}

void BST::inOrderTraversal()
{
	inOrderTraversal(this->pRoot);
}

void BST::inOrderTraversal(BSTNode* pCur)
{
	if (pCur != nullptr)
	{
		inOrderTraversal(pCur->getPLeft());
		cout << *pCur << endl;
		inOrderTraversal(pCur->getPRight());
	}
}

void BST::preOrderTraversal()
{
	preOrderTraversal(this->pRoot);
}

void BST::preOrderTraversal(BSTNode* pCur)
{
	if (pCur != nullptr)
	{
		cout << *pCur << endl;
		preOrderTraversal(pCur->getPLeft());
		preOrderTraversal(pCur->getPRight());
	}
}

void BST::postOrderTraversal()
{
	postOrderTraversal(this->pRoot);
}

void BST::postOrderTraversal(BSTNode* pCur)
{
	if (pCur != nullptr)
	{
		postOrderTraversal(pCur->getPLeft());
		postOrderTraversal(pCur->getPRight());
		cout << *pCur << endl;
	}
}

bool BST::isEmpty()
{
	return this->pRoot == nullptr;
}

void BST::destroyTree()
{
	destroyTree(this->pRoot);
}

void BST::destroyTree(BSTNode* pCur)
{
	// delete each node in the the tree by postorder traversal
	if (pCur != nullptr)
	{
		destroyTree(pCur->getPLeft());
		destroyTree(pCur->getPRight());
		delete pCur;
	}
}
