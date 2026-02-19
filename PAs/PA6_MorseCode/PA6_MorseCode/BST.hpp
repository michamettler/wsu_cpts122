#pragma once

#include "BSTNode.hpp"
#include <iostream>
#include <fstream>

using std::cout;
using std::endl;
using std::ifstream;
using std::string;

template <typename T>
class BST
{
private:
	BSTNode<T>* pRoot;

	void destroyTree(BSTNode<T>* pCur);

	void insertNode(const T& newData, BSTNode<T>* pCur);
	void print(BSTNode<T>* pCur) const;
	BSTNode<T>* search(const T& target, BSTNode<T>* pCur);

public:
	BST(); // construtor
	~BST(); // deconstructor

	void insertNode(const T& newData);
	void print() const;
	BSTNode<T>* search(const T& target);

	bool isEmpty() const;
};

template<typename T>
inline void BST<T>::destroyTree(BSTNode<T>* pCur)
{
	// delete each node in the the tree by postorder traversal
	if (pCur != nullptr)
	{
		destroyTree(pCur->getLeft());
		destroyTree(pCur->getRight());
		delete pCur;
	}
}

template<typename T>
inline void BST<T>::insertNode(const T& newData, BSTNode<T>* pCur)
{
	if (newData < pCur->getData()) {
		if (pCur->getLeft() == nullptr) {
			pCur->setLeft(new BSTNode<T>(newData));
		}
		else {
			insertNode(newData, pCur->getLeft());
		}
	}
	else if (newData > pCur->getData()) {
		if (pCur->getRight() == nullptr) {
			pCur->setRight(new BSTNode<T>(newData));
		}
		else {
			insertNode(newData, pCur->getRight());
		}
	}
}

template<typename T>
inline void BST<T>::print(BSTNode<T>* pCur) const
{
	if (pCur != nullptr)
	{
		print(pCur->getLeft());
		cout << pCur->getData() << endl;
		print(pCur->getRight());
	}
}


template<typename T>
inline BSTNode<T>* BST<T>::search(const T& target, BSTNode<T>* pCur)
{
	if (pCur == nullptr || pCur->getData() == target) {
		return pCur; // found or not in tree
	}

	if (target < pCur->getData()) {
		return search(target, pCur->getLeft());
	}
	else {
		return search(target, pCur->getRight());
	}
}

template<typename T>
inline BST<T>::BST()
{
	pRoot = nullptr;

	ifstream infile("MorseCode.txt");

	if (!infile.is_open()) {
		cout << "Error opening file." << endl;
		return;
	}

	char englishChar;
	string morseCode;

	while (infile >> englishChar >> morseCode) {
		T newData(englishChar, morseCode);
		insertNode(newData);
	}

	infile.close();
}

template<typename T>
inline BST<T>::~BST()
{
	destroyTree(pRoot);
}

template<typename T>
inline void BST<T>::insertNode(const T& newData)
{
	if (isEmpty()) {
		pRoot = new BSTNode<T>(newData);
	}
	else {
		insertNode(newData, pRoot);
	}
}

template<typename T>
inline void BST<T>::print() const
{
	print(pRoot);
}

template<typename T>
inline BSTNode<T>* BST<T>::search(const T& target)
{
	return search(target, pRoot);
}

template<typename T>
inline bool BST<T>::isEmpty() const
{
	return this->pRoot == nullptr;
}
