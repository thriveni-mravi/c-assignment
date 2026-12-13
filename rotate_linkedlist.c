#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *rotateRight(struct Node *head, int k)
{
    if (head == NULL || head->next == NULL || k == 0)
        return head;

    struct Node *tail = head;
    int len = 1;

    while (tail->next != NULL)          /* find length and last node */
    {
        tail = tail->next;
        len++;
    }

    k = k % len;
    if (k == 0)
        return head;

    struct Node *newTail = head;
    for (int i = 1; i < len - k; i++)
        newTail = newTail->next;

    struct Node *newHead = newTail->next;
    newTail->next = NULL;               /* break the list */
    tail->next = head;                  /* join old tail to old head */

    return newHead;
}

int main()
{
    int n, k;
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

    printf("Enter k: ");
    if (scanf("%d", &k) != 1)
        return 1;

    head = rotateRight(head, k);

    printf("Rotated list: ");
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
