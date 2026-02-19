#pragma once

template <typename T>
class BSTNode {
public:
	BSTNode<T>(); // construtor
	BSTNode<T>(const T& newData); // data constructor
	~BSTNode(); // destructor

	void setData(const T& newData);
	T getData() const;

	void setLeft(BSTNode<T>* pLeft);
	BSTNode<T>* getLeft() const;

	void setRight(BSTNode<T>* pRight);
	BSTNode<T>* getRight() const;

private:
	T data;
	BSTNode<T>* pLeft;
	BSTNode<T>* pRight;
};

template<typename T>
inline BSTNode<T>::BSTNode() : data(), pLeft(nullptr), pRight(nullptr)
{
}

template<typename T>
inline BSTNode<T>::BSTNode(const T& newData)
	: data(newData), pLeft(nullptr), pRight(nullptr)
{
}

template<typename T>
inline BSTNode<T>::~BSTNode()
{
	// nothing
}

template<typename T>
inline void BSTNode<T>::setData(const T& newData)
{
	this->data = newData;
}

template<typename T>
inline T BSTNode<T>::getData() const
{
	return this->data;
}

template<typename T>
inline void BSTNode<T>::setLeft(BSTNode<T>* pLeft)
{
	this->pLeft = pLeft;
}

template<typename T>
inline BSTNode<T>* BSTNode<T>::getLeft() const
{
	return this->pLeft;
}

template<typename T>
inline void BSTNode<T>::setRight(BSTNode<T>* pRight)
{
	this->pRight = pRight;
}

template<typename T>
inline BSTNode<T>* BSTNode<T>::getRight() const
{
	return this->pRight;
}