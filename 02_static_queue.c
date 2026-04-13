#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Queue
{
	int data[MAX];
	int front;
	int rear;
};

void initQueue(struct Queue *q)
{
	q->front = -1;
	q->rear = -1;
}

int isEmpty(const struct Queue *q)
{
	return q->front == -1;
}

int isFull(const struct Queue *q)
{
	return q->rear == MAX - 1;
}

int size(const struct Queue *q)
{
	if (isEmpty(q))
		return 0;
	return q->rear - q->front + 1;
}

void printQueue(const struct Queue *q)
{
	if (isEmpty(q))
	{
		printf("Queue is empty\n");
		return;
	}
	printf("Queue:\n");
	for (int i = q->front; i <= q->rear; ++i)
		printf("%d\n", q->data[i]);
	printf("\n");
}

void enqueue(struct Queue *q, int val)
{
	if (isFull(q))
	{
		printf("Overflow: cannot enqueue %d, queue is full\n", val);
		return;
	}
	if (q->front == -1)
		q->front = 0;
	q->data[++q->rear] = val;
	printf("Enqueued %d\n", val);
	printQueue(q);
}

void dequeue(struct Queue *q)
{
	if (isEmpty(q))
	{
		printf("Underflow: queue is empty\n");
		return;
	}
	int val = q->data[q->front];
	if (q->front == q->rear)
	{
		q->front = -1;
		q->rear = -1;
	}
	else
	{
		q->front++;
	}
	printf("Dequeued %d\n", val);
	printQueue(q);
}

void disp_front(const struct Queue *q)
{
	if (isEmpty(q))
	{
		printf("Queue is empty\n");
		return;
	}
	printf("Front element: %d\n", q->data[q->front]);
}

void disp_rear(const struct Queue *q)
{
	if (isEmpty(q))
	{
		printf("Queue is empty\n");
		return;
	}
	printf("Rear element: %d\n", q->data[q->rear]);
}

int main()
{
	struct Queue queue;
	initQueue(&queue);
	while (1)
	{
		printf("Menu:\n");
		printf("1. Enqueue\n");
		printf("2. Dequeue\n");
		printf("3. Display Front Element\n");
		printf("4. Display Rear Element\n");
		printf("5. Display Queue\n");
		printf("6. Size\n");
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
				enqueue(&queue, x);
				break;
			}
			case 2:
				dequeue(&queue);
				break;
			case 3:
				disp_front(&queue);
				break;
			case 4:
				disp_rear(&queue);
				break;
			case 5:
				printQueue(&queue);
				break;
			case 6:
				printf("Size of queue: %d\n", size(&queue));
				break;
			default:
				printf("Invalid choice\n");
		}
	}
	return 0;
}
