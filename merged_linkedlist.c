#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *createList(int n)
{
    struct Node *head = NULL, *tail = NULL;

    for (int i = 0; i < n; i++)
    {
        struct Node *p = malloc(sizeof(struct Node));
        if (p == NULL || scanf("%d", &p->data) != 1)
            exit(1);
        p->next = NULL;

        if (head == NULL)
            head = p;
        else
            tail->next = p;
        tail = p;
    }

    return head;
}

struct Node *mergeLists(struct Node *a, struct Node *b)
{
    struct Node dummy, *tail = &dummy;
    dummy.next = NULL;

    while (a != NULL && b != NULL)
    {
        if (a->data <= b->data)
        {
            tail->next = a;
            a = a->next;
        }
        else
        {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }

    tail->next = (a != NULL) ? a : b;   /* attach the remaining nodes */

    return dummy.next;
}

int main()
{
    int n, m;

    printf("Enter size of list1: ");
    if (scanf("%d", &n) != 1) return 1;
    printf("Enter sorted elements of list1: ");
    struct Node *list1 = createList(n);

    printf("Enter size of list2: ");
    if (scanf("%d", &m) != 1) return 1;
    printf("Enter sorted elements of list2: ");
    struct Node *list2 = createList(m);

    struct Node *head = mergeLists(list1, list2);

    printf("Merged list: ");
    while (head != NULL)
    {
        printf("%d ", head->data);
        struct Node *old = head;
        head = head->next;
        free(old);
    }
    printf("\n");

    return 0;
}
