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
	for (int i = q->front; i <= q->rear; ++i)
		printf("%d ", q->data[i]);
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
}

int dequeue(struct Queue *q)
{
	if (isEmpty(q))
	{
		printf("Underflow: queue is empty\n");
		return -1;
	}
	int val = q->data[q->front];
	if (q->front == q->rear)
	{
		q->front = -1;
		q->rear = -1;
	}
	else
		q->front++;
	return val;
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

int findMax(struct Queue *q)
{
	int n = size(q);
	if (n == 0)
	{
		printf("Queue is empty\n");
		return -1;
	}

	int max = 0;
	int hasMax = 0;
	for (int i = 0; i < n; i++)
	{
		int x = dequeue(q);
		if (!hasMax || x > max)
		{
			max = x;
			hasMax = 1;
		}
		enqueue(q, x);
	}

	return max;
}

int main()
{
	struct Queue q;
	initQueue(&q);
	int n;
	printf("Enter number of elements to enqueue: ");
	scanf("%d", &n);
	if (n < 0 || n > MAX)
	{
		printf("Invalid size\n");
		return 1;
	}
	printf("Enter %d elements:\n", n);
	for (int i = 0; i < n; i++)
	{
		int x;
		scanf("%d", &x);
		enqueue(&q, x);
	}
	printf("Original queue:\n");
	printQueue(&q);
	printf("Max element: %d\n", findMax(&q));
	printf("Queue after findMax():\n");
	printQueue(&q);

	return 0;
}