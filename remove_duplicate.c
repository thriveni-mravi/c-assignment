#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *deleteDuplicates(struct Node *head)
{
    struct Node *curr = head;

    while (curr != NULL && curr->next != NULL)
    {
        if (curr->data == curr->next->data)
        {
            struct Node *dup = curr->next;
            curr->next = dup->next;     /* unlink the duplicate */
            free(dup);
        }
        else
        {
            curr = curr->next;
        }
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

    printf("Enter the sorted elements: ");
    for (int i = 0; i < n; i++)
    {
        struct Node *p = malloc(sizeof(struct Node));
        if (p == NULL || scanf("%d", &p->data) != 1)
            return 1;
        p->next = NULL;
        *tail = p;
        tail = &p->next;
    }

    head = deleteDuplicates(head);

    printf("List after removing duplicates: ");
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
