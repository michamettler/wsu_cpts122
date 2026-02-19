#pragma once
template< class NODETYPE > class List; // forward declaration

template<class NODETYPE>
class ListNode
{
	friend class List< NODETYPE >; // make List a friend
public:
	ListNode(const NODETYPE& newData); // copy constructor
	NODETYPE getData() const; // return data in the node
private:
	NODETYPE data; // data
	ListNode< NODETYPE >* nextPtr; // next node in the list
};

template< class NODETYPE >
class List
{
public:
	List(); // constructor
	~List(); // destructor
	void insertAtFront(const NODETYPE& newData);
	void insertAtBack(const NODETYPE& newData);
	bool removeFromFront(NODETYPE& removedData);
	bool removeFromBack(NODETYPE& removedData);
	bool isEmpty() const;
	void print() const;
private:
	ListNode< NODETYPE >* firstPtr; // pointer to first node
	ListNode< NODETYPE >* lastPtr; // pointer to last node
	// Utility function to allocate a new node
	ListNode< NODETYPE >* getNewNode(const NODETYPE& newData);
};

// ListNode implementations
template<class NODETYPE>
inline ListNode<NODETYPE>::ListNode(const NODETYPE& newData)
	: data(newData), nextPtr(nullptr)
{
}

template<class NODETYPE>
inline NODETYPE ListNode<NODETYPE>::getData() const
{
	return data;
}

// List implementations
template<class NODETYPE>
inline List<NODETYPE>::List()
	: firstPtr(nullptr), lastPtr(nullptr)
{
}

template<class NODETYPE>
inline List<NODETYPE>::~List()
{
	// Delete all nodes
	ListNode<NODETYPE>* currentPtr = firstPtr;
	ListNode<NODETYPE>* tempPtr;

	while (currentPtr != nullptr)
	{
		tempPtr = currentPtr;
		currentPtr = currentPtr->nextPtr;
		delete tempPtr;
	}
}

template<class NODETYPE>
inline void List<NODETYPE>::insertAtFront(const NODETYPE& newData)
{
	ListNode<NODETYPE>* newPtr = getNewNode(newData);

	if (isEmpty()) // List is empty
	{
		firstPtr = lastPtr = newPtr;
	}
	else // List is not empty
	{
		newPtr->nextPtr = firstPtr;
		firstPtr = newPtr;
	}
}

template<class NODETYPE>
inline void List<NODETYPE>::insertAtBack(const NODETYPE& newData)
{
	ListNode<NODETYPE>* newPtr = getNewNode(newData);

	if (isEmpty()) // List is empty
	{
		firstPtr = lastPtr = newPtr;
	}
	else // List is not empty
	{
		lastPtr->nextPtr = newPtr;
		lastPtr = newPtr;
	}
}

template<class NODETYPE>
inline bool List<NODETYPE>::removeFromFront(NODETYPE& removedData)
{
	if (isEmpty()) // List is empty
	{
		return false;
	}

	ListNode<NODETYPE>* tempPtr = firstPtr;
	removedData = firstPtr->data;

	if (firstPtr == lastPtr) // Only one element
	{
		firstPtr = lastPtr = nullptr;
	}
	else // More than one element
	{
		firstPtr = firstPtr->nextPtr;
	}

	delete tempPtr;
	return true;
}

template<class NODETYPE>
inline bool List<NODETYPE>::removeFromBack(NODETYPE& removedData)
{
	if (isEmpty()) // List is empty
	{
		return false;
	}

	ListNode<NODETYPE>* tempPtr = lastPtr;
	removedData = lastPtr->data;

	if (firstPtr == lastPtr) // Only one element
	{
		firstPtr = lastPtr = nullptr;
	}
	else // More than one element
	{
		ListNode<NODETYPE>* currentPtr = firstPtr;
		while (currentPtr->nextPtr != lastPtr)
		{
			currentPtr = currentPtr->nextPtr;
		}

		lastPtr = currentPtr;
		currentPtr->nextPtr = nullptr;
	}

	delete tempPtr;
	return true;
}

template<class NODETYPE>
inline bool List<NODETYPE>::isEmpty() const
{
	return firstPtr == nullptr;
}

template<class NODETYPE>
inline void List<NODETYPE>::print() const
{
	if (isEmpty())
	{
		std::cout << "The list is empty\n";
		return;
	}

	ListNode<NODETYPE>* currentPtr = firstPtr;

	while (currentPtr != nullptr)
	{
		std::cout << currentPtr->data << " ";
		currentPtr = currentPtr->nextPtr;
	}

	std::cout << std::endl;
}

template<class NODETYPE>
inline ListNode<NODETYPE>* List<NODETYPE>::getNewNode(const NODETYPE& newData)
{
	return new ListNode<NODETYPE>(newData);
}