#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int val;
    struct Node *next;
};

struct Node *createNode(int n)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->val=n;
    newNode->next=newNode;
    return newNode;
}

struct Node *insertFront(struct Node *head, int n)
{
    struct Node *newNode = createNode(n);
    if (head == NULL)
        return newNode;
    struct Node *tail = head;
    while (tail->next != head)
        tail = tail->next;
    newNode->next = head;
    tail->next = newNode;
    return newNode;
}

struct Node *insertEnd(struct Node *head, int n)
{
    struct Node *newNode = createNode(n);
    if (head == NULL)
        return newNode;
    struct Node *tail = head;
    while (tail->next != head)
        tail = tail->next;
    tail->next = newNode;
    newNode->next = head;
    return head;
}

struct Node *insertPos(struct Node *head, int p, int n)
{
    if (p < 1)
        return head;
    if (p == 1)
        return insertFront(head, n);
    if (head == NULL)
    {
        printf("Invalid position!\n");
        return head;
    }
    struct Node *cur = head;
    int i = 1;
    while (i < p - 1 && cur->next != head)
    {
        cur = cur->next;
        i++;
    }
    if (i < p - 1)
    {
        printf("Invalid position!\n");
        return head;
    }
    if (cur->next == head)
        return insertEnd(head, n);
    struct Node *newNode = createNode(n);
    newNode->next = cur->next;
    cur->next = newNode;
    return head;
}

struct Node *delFront(struct Node *head)
{
    if (head == NULL)
        return NULL;
    if (head->next == head)
    {
        free(head);
        return NULL;
    }
    struct Node *tail = head;
    while (tail->next != head)
        tail = tail->next;
    struct Node *t = head;
    head = head->next;
    tail->next = head;
    free(t);
    return head;
}

struct Node *delEnd(struct Node *head)
{
    if (head == NULL)
        return NULL;
    if (head->next == head)
    {
        free(head);
        return NULL;
    }
    struct Node *prev = head;
    while (prev->next->next != head)
        prev = prev->next;
    free(prev->next);
    prev->next = head;
    return head;
}

struct Node* delPos(struct Node* head, int p)
{
    if (head == NULL || p <= 0) 
        return head;
    if (p == 1) 
    {
        return delFront(head);
    }
    struct Node* cur = head;
    int c = 1;
    while (cur->next != head && c < p - 1) 
    {
        cur = cur->next;
        c++;
    }
    if (cur->next == head) 
    {
        printf("Invalid position!\n");
        return head;
    }
    struct Node* nodeToDelete = cur->next;
    cur->next = nodeToDelete->next;
    if (nodeToDelete == head)
        head = nodeToDelete->next;
    free(nodeToDelete);
    return head;
}

void printList(struct Node *head)
{
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }
    struct Node *cur = head;
    do
    {
        printf("%d", cur->val);
        if (cur->next != head)
            printf(" ");
        cur = cur->next;
    } while (cur != head);
    printf("\n");
}

int main()
{
    struct Node *head = NULL;
    while (1)
    {
        printf("Menu:\n");
        printf("Insertion - \n");
        printf("1. At the beginning\n");
        printf("2. At a position\n");
        printf("3. At the end\n");
        printf("Deletion - \n");
        printf("4. At the beginning\n");
        printf("5. At a position\n");
        printf("6. At the end\n");
        printf("Enter Your Choice (Press 0 to exit): ");
        int c; int n; int p;
        scanf("%d",&c);
        switch(c)
        {
            case 0:
                printf("Exiting...\n");
                return 0;
            case 1:
                printf("Enter the element:");
                scanf("%d",&n);
                head = insertFront(head,n);
                printList(head);
                break;
            case 2:
                printf("Enter the position:");
                scanf("%d",&p);
                printf("Enter the element:");
                scanf("%d",&n);
                head = insertPos(head,p,n);
                printList(head);
                break;
            case 3:
                printf("Enter the element:");
                scanf("%d",&n);
                head = insertEnd(head,n);
                printList(head);
                break;
            case 4:
                head = delFront(head);
                printList(head);
                break;
            case 5:
                printf("Enter the position:");
                scanf("%d",&p);
                head = delPos(head,p);
                printList(head);
                break;
            case 6:
                head = delEnd(head);
                printList(head);
                break;    
            default:
                printf("Invalid Choice\n");
                break;
        }
    }
}