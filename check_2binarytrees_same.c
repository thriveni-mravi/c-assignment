#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX 205

struct Node
{
    int data;
    struct Node *left, *right;
};

struct Node *newNode(char s[])
{
    if (strcmp(s, "null") == 0)
        return NULL;

    struct Node *p = malloc(sizeof(struct Node));
    if (p == NULL)
        exit(1);
    p->data = atoi(s);
    p->left = p->right = NULL;
    return p;
}

/* reads the size and values, then builds the tree level by level */
struct Node *readTree(char name)
{
    struct Node *queue[MAX], *root = NULL;
    int front = 0, rear = 0, n;
    char s[20];

    printf("Enter number of values in %c (including null): ", name);
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX)
        exit(1);
    if (n == 0)
        return NULL;

    printf("Enter the values of %c in level order: ", name);
    for (int i = 0; i < n; i++)
    {
        if (scanf("%19s", s) != 1)
            exit(1);

        struct Node *node = newNode(s);

        if (i == 0)
            root = node;
        else if (front < rear)
        {
            if (i % 2 == 1)
                queue[front]->left = node;
            else
                queue[front++]->right = node;
        }

        if (node != NULL)
            queue[rear++] = node;
    }

    return root;
}

bool isSameTree(struct Node *p, struct Node *q)
{
    if (p == NULL && q == NULL)
        return true;

    if (p == NULL || q == NULL)
        return false;

    return p->data == q->data &&
           isSameTree(p->left, q->left) &&
           isSameTree(p->right, q->right);
}

int main()
{
    struct Node *p = readTree('p');
    struct Node *q = readTree('q');

    printf("%s\n", isSameTree(p, q) ? "true" : "false");

    return 0;
}
