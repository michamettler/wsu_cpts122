#include "DoublyLinkedList.h"

Node* makeNode(Contact newData)
{
	Node* pMem = malloc(sizeof(Node)); // allocates around 42 bytes for the Node

	// we try to allocate space on the heap for a movie
	if (pMem != NULL) {
		// we allocated space for a Node successfully
		//  (*pMem).
		pMem->pNext = NULL;
		pMem->pPrev = NULL;
		strcpy(pMem->data.email, newData.email);
		strcpy(pMem->data.name, newData.name);
		strcpy(pMem->data.title, newData.title);
		strcpy(pMem->data.phone, newData.phone);
	}

	return pMem;
}

Boolean insertContactAtFront(Node** pList, Contact newData)
{
	Boolean success = FALSE; // didn't allocate space; insert failed

	Node* pMem = makeNode(newData);

	if (pMem != NULL) // make sure space was allocated on heap
	{
		// yes, we have space for a node and it's initialized
		pMem->pNext = *pList; // *pList -> pHead
		pMem->pPrev = NULL;
		*pList = pMem;

		success = TRUE;
	}

	return success;
}

Boolean insertContactInOrder(Node** pList, Contact newData)
{
	Node* pMem = makeNode(newData), * pCur = *pList, * pPrev = NULL;
	int success = FALSE;

	if (pMem != NULL) {
		// we allocated space on the heap for a node
		success = TRUE;

		// we relying on short-circuit evaluation with &&
		while (pCur != NULL && strcmp(newData.name, pCur->data.name) > 0) {
			pPrev = pCur;
			pCur = pCur->pNext; // go to the next node in sequence
		}

		// we found the spot to insert into the list based on dictionary order

		// check if list is empty
		if (*pList == NULL) {
			// empty list
			*pList = pMem; // add node to empty list
		}
		else {
			if (pPrev == NULL) {
				// inserting at front of non empty list
				pMem->pNext = *pList; // *pList -> pHead
				(*pList)->pPrev = pMem;
				pMem->pPrev = NULL;
				*pList = pMem;
			}
			else {
				//inserting somewhere in the middle or at the end
				pMem->pPrev = pPrev;
				pMem->pNext = pCur;

				if (pCur != NULL) {
					pCur->pPrev = pMem;
				}
				pPrev->pNext = pMem;
			}
		}

	}

	return success;
}

Boolean deleteContact(Node** pList, Contact searchContact)
{
	int deleted = FALSE;

	Node* pCur = *pList;

	// we relying on short-circuit evaluation with &&
	while (pCur != NULL && strcmp(searchContact.name, pCur->data.name) != 0) {
		pCur = pCur->pNext; // go to the next node in sequence
	}

	// we found the spot to delete (pCur) based on dictionary order
	if (pCur != NULL) {
		if (pCur->pPrev == NULL) {
			// deleting at the front
			pCur->pNext->pPrev = NULL;
			*pList = pCur->pNext;
		}
		else if (pCur->pNext != NULL) {
			// deleting somewhere in the middle
			pCur->pNext->pPrev = pCur->pPrev;
			pCur->pPrev = pCur->pNext;
		}
		else {
			// deleting at the end
			pCur->pPrev->pNext = NULL;
		}

		free(pCur);
		deleted = TRUE;
	}
	else {
		deleted = FALSE;
	}

	return deleted;
}

Boolean editContact(Node* pList, Contact searchContact)
{
	int edited = FALSE;
	Node* pCur = pList;

	// we relying on short-circuit evaluation with &&
	while (pCur != NULL && strcmp(searchContact.name, pCur->data.name) > 0) {
		pCur = pCur->pNext; // go to the next node in sequence
	}

	if (pCur != NULL) {
		// we found our contact do edit
		strcpy(pCur->data.email, searchContact.email);
		strcpy(pCur->data.name, searchContact.name);
		strcpy(pCur->data.title, searchContact.title);
		strcpy(pCur->data.phone, searchContact.phone);
		edited = TRUE;
	}
	else {
		// contact not found
		edited = FALSE;
	}

	return edited;
}

void printList(Node* pList)
{
	Node* pCur = pList;

	printf("--> ");

	while (pCur != NULL) // not the end of the list
	{
		printf("N: %s P: %s E: %s, T: %s-->\n", pCur->data.name, pCur->data.phone, pCur->data.email, pCur->data.title);
		pCur = pCur->pNext;
	}

	printf("\n");
}


