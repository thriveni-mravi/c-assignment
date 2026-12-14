#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5000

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

/* builds the tree level by level using a queue */
struct Node *buildTree(int n)
{
    struct Node *queue[MAX], *root = NULL;
    int front = 0, rear = 0;
    char s[20];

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

void levelOrder(struct Node *root)
{
    struct Node *queue[MAX];
    int front = 0, rear = 0;

    if (root != NULL)
        queue[rear++] = root;

    printf("[");
    while (front < rear)
    {
        int size = rear - front;        /* nodes in this level */

        printf("[");
        for (int i = 0; i < size; i++)
        {
            struct Node *p = queue[front++];

            printf("%d", p->data);
            if (i < size - 1)
                printf(",");

            if (p->left != NULL)
                queue[rear++] = p->left;
            if (p->right != NULL)
                queue[rear++] = p->right;
        }
        printf("]");

        if (front < rear)
            printf(",");
    }
    printf("]\n");
}

int main()
{
    int n;

    printf("Enter number of values (including null): ");
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX)
        return 1;

    if (n > 0)
        printf("Enter the values in level order: ");
    struct Node *root = buildTree(n);

    printf("Level order traversal: ");
    levelOrder(root);

    return 0;
}
