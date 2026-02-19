#pragma once

#include "Node.hpp"
#include <iostream>

using std::string;

template <typename T>
class List
{
public:
	List(); // constructor
	~List(); // destructor
	void insertAtFront(const T& newData);
	Node<T>* peek();
	bool isEmpty();

private:
	Node<T>* pRoot;
	void deleteList();
};

template<typename T>
inline List<T>::List() : pRoot(nullptr)
{
}

template<typename T>
inline List<T>::~List()
{
	deleteList();
}

template<typename T>
inline void List<T>::insertAtFront(const T& newData)
{
	Node<T>* pMem = new Node<T>(newData);
	pMem->setNext(pRoot);
	pRoot = pMem;
}

template<typename T>
inline Node<T>* List<T>::peek() {
	return pRoot;
}

template<typename T>
inline bool List<T>::isEmpty() {
	return pRoot == nullptr;
}

template<typename T>
inline void List<T>::deleteList()
{
	Node<T>* pCur = pRoot;
	Node<T>* pTemp = nullptr;

	while (pCur != nullptr)
	{
		pTemp = pCur;
		pCur = pCur->getNext();
		delete pTemp;
	}

	pRoot = nullptr;
}