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

int size(const struct Stack *s)
{
	return s->top + 1;
}

void printStack(const struct Stack *s)
{
	if (isEmpty(s))
	{
		printf("Stack is empty\n");
		return;
	}

	printf("Stack:\n");
	for (int i = s->top; i >= 0; --i)
		printf("%d\n", s->data[i]);
	printf("\n");
}

void push(struct Stack *s, int val)
{
	if (isFull(s))
	{
		printf("Overflow: cannot push %d, stack is full\n", val);
		return;
	}
	s->data[++s->top] = val;
	printf("Pushed %d\n", val);
	printStack(s);
}

void pop(struct Stack *s)
{
	if (isEmpty(s))
	{
		printf("Underflow: stack is empty\n");
		return;
	}
	int val = s->data[s->top--];
	printf("Popped %d\n", val);
	printStack(s);
}

void disp_top(const struct Stack *s)
{
	if (isEmpty(s))
	{
		printf("Stack is empty\n");
		return;
	}
	printf("Top element: %d\n", s->data[s->top]);
}

int main()
{
	struct Stack stack;
	initStack(&stack);

	while (1)
	{
		printf("Menu:\n");
		printf("1. Push\n");
		printf("2. Pop\n");
		printf("3. Display Top Element\n");
		printf("4. Display Stack\n");
		printf("5. Size\n");
		printf("0. Exit\n");
		printf("Enter your choice: ");
		int choice;
		scanf("%d", &choice);
		switch (choice)
		{
			case 0:
				printf("Exiting...\n");
				return 0;
			case 1:
			{
				int x;
				printf("Enter element to push: ");
				scanf("%d", &x);
				push(&stack, x);
				break;
			}
			case 2:
				pop(&stack);
				break;
			case 3:
				disp_top(&stack);
				break;
			case 4:
				printStack(&stack);
				break;
			case 5:
				printf("Size of stack: %d\n", size(&stack));
				break;
			default:
				printf("Invalid choice\n");
		}
	}
	return 0;
}
