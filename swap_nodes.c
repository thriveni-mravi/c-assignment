#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *swapPairs(struct Node *head)
{
    struct Node **link = &head;

    while (*link != NULL && (*link)->next != NULL)
    {
        struct Node *first = *link;
        struct Node *second = first->next;

        first->next = second->next;
        second->next = first;
        *link = second;

        link = &first->next;
    }

    return head;
}

int main()
{
    int n;
    struct Node *head = NULL, **tail = &head;

    printf("Enter number of nodes: ");
    if (scanf("%d", &n) != 1)
        return 1;

    printf("Enter the elements: ");
    for (int i = 0; i < n; i++)
    {
        struct Node *p = malloc(sizeof(struct Node));
        if (p == NULL || scanf("%d", &p->data) != 1)
            return 1;
        p->next = NULL;
        *tail = p;
        tail = &p->next;
    }

    head = swapPairs(head);

    printf("List after swapping: ");
    while (head != NULL)
    {
        struct Node *old = head;
        printf("%d ", head->data);
        head = head->next;
        free(old);
    }
    printf("\n");

    return 0;
}
