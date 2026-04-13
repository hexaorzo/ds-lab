#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int val;
    struct Node *next;
    struct Node *prev;
};

struct Node *createNode(int n)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->val=n;
    newNode->next=NULL;
    newNode->prev=NULL;
    return newNode;
}

struct Node *insertFront(struct Node *head, int n)
{
    struct Node *newNode = createNode(n);
    newNode->next=head;
    if (head != NULL)
        head->prev = newNode;
    return newNode;
}

struct Node *insertEnd(struct Node *head, int n)
{
    struct Node *newNode = createNode(n);
    if (head == NULL)
        return newNode;
    struct Node *l = head;
    while (l->next != NULL)
        l = l->next;
    l->next = newNode;
    newNode->prev = l;
    return head;
}

struct Node *insertPos(struct Node *head, int p, int n)
{
    if (p < 1)
        return head;
    if (p == 1)
    {
        return insertFront(head, n);
    }
    struct Node *cur = head;
    for (int i = 1; i < p - 1 && cur != NULL; i++)
        cur = cur->next;
    if (cur == NULL)
    {
        printf("Invalid position!\n");
        return head;
    }
    struct Node *newNode = createNode(n);
    newNode->next = cur->next;
    newNode->prev = cur;
    cur->next = newNode;
    if (newNode->next != NULL)
        newNode->next->prev = newNode;
    return head;
}

struct Node *delFront(struct Node *head)
{
    if (head == NULL)
        return NULL;
    struct Node *t = head;
    head = head->next;
    if (head != NULL)
        head->prev = NULL;
    free(t);
    return head;
}

struct Node *delEnd(struct Node *head)
{
    if (head == NULL)
        return NULL;
    struct Node *last = head;
    while (last->next != NULL)
        last = last->next;
    if (last->prev != NULL)
        last->prev->next = NULL;
    else
        head = NULL;
    free(last);
    return head;
}

struct Node* delPos(struct Node* head, int p)
{
    if (head == NULL || p <= 0)
        return head;
    struct Node* nodeToDelete = head;
    int c = 1;
    while (nodeToDelete != NULL && c < p)
    {
        nodeToDelete = nodeToDelete->next;
        c++;
    }
    if (nodeToDelete == NULL)
    {
        printf("Invalid position!\n");
        return head;
    }
    if (nodeToDelete->prev != NULL)
        nodeToDelete->prev->next = nodeToDelete->next;
    else
        head = nodeToDelete->next;
    if (nodeToDelete->next != NULL)
        nodeToDelete->next->prev = nodeToDelete->prev;
    free(nodeToDelete);
    return head;
}

void printList(struct Node *head)
{
    struct Node *cur = head;
    while (cur != NULL)
    {
        printf("%d", cur->val);
        if (cur->next != NULL)
            printf(" ");
        cur = cur->next;
    }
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
                exit(1);
                break;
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