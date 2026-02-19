#include "Stack.h"

int isEmpty(Stack s)
{
    return s.pTop == NULL;
}

StackNode* createNode(double newData)
{
    StackNode* pMem = malloc(sizeof(StackNode));

    if (pMem != NULL)
    {
        // allocated space for a node on the heap
        pMem->pNext = NULL;
        pMem->data = newData; // struct assignment
    }

    return pMem;
}

int push(Stack* pStack, double newData)
{
    int success = 0;
    StackNode* pMem = createNode(newData);

    if (pMem != NULL)
    {
        // allocated space
        pMem->pNext = pStack->pTop;
        pStack->pTop = pMem;

        success = 1;
    }

    return success;
}

double peek(Stack s)
{
    return s.pTop->data;
}

void pop(Stack* pStack)
{
	StackNode* toDelete = pStack->pTop;

    pStack->pTop = toDelete->pNext;
	free(toDelete);
}
