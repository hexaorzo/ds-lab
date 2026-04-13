#include <stdio.h>
#include <stdlib.h>

struct Node {
	int data;
	struct Node *next;
};

static struct Node *head = NULL;

void printStack()
{
	if (head == NULL) 
    {
		printf("Stack is empty\n");
		return;
	}
	printf("Stack:\n");
	struct Node *cur = head;
	while (cur) 
    {
		printf("%d\n", cur->data);
		cur = cur->next;
	}
}

void push(int val)
{
	struct Node *n = (struct Node *)malloc(sizeof(struct Node));
	n->data = val;
	n->next = head;
	head = n;
	printf("Pushed %d\n", val);
	printStack();
}

void pop()
{
	if (head == NULL) 
    {
		printf("Underflow: stack is empty\n");
		return;
	}
	struct Node *tmp = head;
	int val = tmp->data;
	head = head->next;
	free(tmp);
	printf("Popped %d\n", val);
	printStack();
}

void disp_top()
{
	if (head == NULL) 
    {
		printf("Stack is empty\n");
		return;
	}
	printf("Top element: %d\n", head->data);
}

int main()
{
	while (1) 
    {
		printf("Menu:\n");
		printf("1. Push\n");
		printf("2. Pop\n");
		printf("3. Display Top Element\n");
		printf("4. Display Stack\n");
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
				push(x);
				break;
			}
			case 2:
				pop();
				break;
			case 3:
				disp_top();
				break;
			case 4:
				printStack();
				break;
			default:
				printf("Invalid choice\n");
		}
	}
	return 0;
}
