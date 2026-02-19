// This example illustrates how to implement a stack in C using links. We'll
// implement our linked stack structure and use it to reverse a string.

// History: 9/15/25 - Designed the structs required for the application including:
//                    Data, Node, and Stack. Implemented createNode (), push (), and
//                    peek (). We'll complete the other functions on Wed, 9/17.

#include "Stack.h"
#include "TestStack.h"

int main(void)
{
	Stack* pStack;
	beforeEach(&pStack);

	int successPush = testPush(&pStack);
	int successPop = testPop(&pStack);
	int successPeek = testPeek(&pStack);

	printf("Push: %d, Pop: %d, Peek: %d", successPush, successPop, successPeek);
	return 0;
}

int towerOfHanoi() {

}