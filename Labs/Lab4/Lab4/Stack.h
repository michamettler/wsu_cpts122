#ifndef STACK_H
#define STACK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct stackNode
{
	double data;
	struct node* pNext;
} StackNode;

typedef struct stack
{
	StackNode* pTop; // pHead
} Stack;

StackNode* createNode(double newData);
int isEmpty(StackNode* pTop);
StackNode* createNode(double newData);
int push(Stack* pStack, double newData);
// precondition: stack must not be empty
void pop(Stack* pStack); // we'll complete in class Wed, 9/17
// precondition: stack must not be empty
double peek(Stack s);

#endif