#include <stdio.h>
#include <stdlib.h>

struct Node {
	int data;
	struct Node *next;
};

static struct Node *front = NULL;
static struct Node *rear = NULL;

void printQueue()
{
	if (front == NULL) 
    {
		printf("Queue is empty\n");
		return;
	}
	printf("Queue:\n");
	struct Node *cur = front;
	while (cur) 
    {
		printf("%d\n", cur->data);
		cur = cur->next;
	}
}

void enqueue(int val)
{
	struct Node *n = (struct Node *)malloc(sizeof(struct Node));
	n->data = val;
	n->next = NULL;
	if (rear == NULL)
	{
		front = rear = n;
	}
	else
	{
		rear->next = n;
		rear = n;
	}
	printf("Enqueued %d\n", val);
	printQueue();
}

void dequeue()
{
	if (front == NULL) 
    {
		printf("Underflow: queue is empty\n");
		return;
	}
	struct Node *tmp = front;
	int val = tmp->data;
	front = front->next;
	if (front == NULL)
	{
		rear = NULL;
	}
	free(tmp);
	printf("Dequeued %d\n", val);
	printQueue();
}

void disp_front()
{
	if (front == NULL) 
    {
		printf("Queue is empty\n");
		return;
	}
	printf("Front element: %d\n", front->data);
}

void disp_rear()
{
	if (rear == NULL)
	{
		printf("Queue is empty\n");
		return;
	}
	printf("Rear element: %d\n", rear->data);
}

int main()
{
	while (1) 
    {
		printf("Menu:\n");
		printf("1. Enqueue\n");
		printf("2. Dequeue\n");
		printf("3. Display Front Element\n");
		printf("4. Display Rear Element\n");
		printf("5. Display Queue\n");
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
				printf("Enter element to enqueue: ");
				scanf("%d", &x);
				enqueue(x);
				break;
			}
			case 2:
				dequeue();
				break;
			case 3:
				disp_front();
				break;
			case 4:
				disp_rear();
				break;
			case 5:
				printQueue();
				break;
			default:
				printf("Invalid choice\n");
		}
	}
	return 0;
}
