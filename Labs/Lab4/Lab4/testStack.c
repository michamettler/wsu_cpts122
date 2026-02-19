#include "testStack.h"

void beforeEach(Stack* pStack) {

	pStack->pTop = NULL;

	push(pStack, 4.4);
	push(pStack, 3.3);
}

int testPush(Stack* pStack)
{
	double data = 5.5;

	double before = peek(*pStack);
	int success = push(pStack, data);
	double after = peek(*pStack);

	return success = 1 && after == data;
}

int testPop(Stack* pStack)
{
	double before = peek(*pStack);
	pop(pStack);
	double after = peek(*pStack);

	return before != after;
}

int testPeek(Stack* pStack)
{
	double data = 5.5;

	push(pStack, data);

	return peek(*pStack) == data;
}
