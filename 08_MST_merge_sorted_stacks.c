#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Stack
{
	int data[MAX];
	int top;
};

void initStack(struct Stack *s)
{
	s->top = -1;
}

int isEmpty(const struct Stack *s)
{
	return s->top == -1;
}

int isFull(const struct Stack *s)
{
	return s->top == MAX - 1;
}

void push(struct Stack *s, int val)
{
	if (isFull(s))
	{
		printf("Overflow: cannot push %d, stack is full\n", val);
		return;
	}
	s->data[++s->top] = val;
}

int top(const struct Stack *s)
{
	if (isEmpty(s))
	{
		printf("Stack is empty\n");
		return -1;
	}
	return s->data[s->top];
}

int pop(struct Stack *s)
{
	if (isEmpty(s))
	{
		printf("Underflow: stack is empty\n");
		return -1;
	}
	return s->data[s->top--];
}

void printStack(const struct Stack *s)
{
	if (isEmpty(s))
	{
		printf("Stack is empty\n");
		return;
	}
	printf("Stack (Top to Bottom): ");
	for (int i = s->top; i >= 0; --i)
	{
		printf("%d", s->data[i]);
		if (i != 0)
			printf(" ");
	}
	printf("\n");
}

struct Stack mergeSortedStacks(struct Stack *stackA, struct Stack *stackB)
{
	struct Stack result;
	struct Stack temp;
	initStack(&result);
	initStack(&temp);
	while (!isEmpty(stackA) && !isEmpty(stackB))
	{
		int topA = top(stackA);
		int topB = top(stackB);

		if (topA <= topB)
			push(&temp, pop(stackA));
		else
			push(&temp, pop(stackB));
	}
	while (!isEmpty(stackA))
		push(&temp, pop(stackA));
	while (!isEmpty(stackB))
		push(&temp, pop(stackB));
	while (!isEmpty(&temp))
		push(&result, pop(&temp));
	return result;
}

int main()
{
	struct Stack stackA, stackB, merged;
	initStack(&stackA);
	initStack(&stackB);
	printf("Enter number of elements in Stack A: ");
	int n;
	scanf("%d", &n);
	printf("Enter %d elements of Stack A:\n", n);
	for (int i = 0; i < n; ++i)
	{
		int val;
		scanf("%d", &val);
		push(&stackA, val);
	}

	printf("\nEnter number of elements in Stack B: ");
	scanf("%d", &n);
	printf("Enter %d elements of Stack B:\n", n);
	for (int i = 0; i < n; ++i)
	{
		int val;
		scanf("%d", &val);
		push(&stackB, val);
	}

	printf("\nStack A: ");
	printStack(&stackA);
	printf("Stack B: ");
	printStack(&stackB);

	merged = mergeSortedStacks(&stackA, &stackB);

	printf("\nMerged Stack (min on top): ");
	printStack(&merged);

	return 0;
}
