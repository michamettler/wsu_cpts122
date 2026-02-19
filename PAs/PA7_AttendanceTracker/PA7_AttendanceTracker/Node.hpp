#pragma once

template <typename T>
class Node
{
public:
	Node<T>(); // construtor
	Node<T>(const T& newData); // data constructor
	~Node(); // destructor

	// getters
	T getData() const;
	Node<T>* getNext() const;

	// setters
	void setData(const T& newData);
	void setNext(Node<T>* pNext);

private:
	T data;
	Node<T>* pNext;
};

template<typename T>
inline Node<T>::Node() : data(), pNext(nullptr)
{
}

template<typename T>
inline Node<T>::Node(const T& newData)
	: data(newData), pNext(nullptr)
{
}

template<typename T>
inline Node<T>::~Node()
{
	// nothing
}

template<typename T>
inline void Node<T>::setData(const T& newData)
{
	this->data = newData;
}

template<typename T>
inline T Node<T>::getData() const
{
	return this->data;
}

template<typename T>
inline void Node<T>::setNext(Node<T>* pNext)
{
	this->pNext = pNext;
}

template<typename T>
inline Node<T>* Node<T>::getNext() const
{
	return this->pNext;
}

