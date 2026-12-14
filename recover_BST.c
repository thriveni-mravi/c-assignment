#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 2005

struct Node
{
    int data;
    struct Node *left, *right;
};

struct Node *first = NULL, *second = NULL, *prev = NULL;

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

/* inorder of a BST must be increasing; find the two wrong nodes */
void findSwapped(struct Node *root)
{
    if (root == NULL)
        return;

    findSwapped(root->left);

    if (prev != NULL && prev->data > root->data)
    {
        if (first == NULL)
            first = prev;
        second = root;
    }
    prev = root;

    findSwapped(root->right);
}

void recoverTree(struct Node *root)
{
    findSwapped(root);

    if (first != NULL)
    {
        int temp = first->data;
        first->data = second->data;
        second->data = temp;
    }
}

/* prints the tree level by level, without the trailing nulls */
void printTree(struct Node *root)
{
    struct Node *queue[2 * MAX + 1];
    int front = 0, rear = 0, last = 0;

    queue[rear++] = root;

    while (front < rear)
    {
        struct Node *p = queue[front++];

        if (p != NULL)
        {
            last = front;
            queue[rear++] = p->left;
            queue[rear++] = p->right;
        }
    }

    printf("[");
    for (int i = 0; i < last; i++)
    {
        if (i > 0)
            printf(",");
        if (queue[i] == NULL)
            printf("null");
        else
            printf("%d", queue[i]->data);
    }
    printf("]\n");
}

int main()
{
    int n;

    printf("Enter number of values (including null): ");
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX)
        return 1;

    printf("Enter the values in level order: ");
    struct Node *root = buildTree(n);

    recoverTree(root);

    printf("Recovered tree: ");
    printTree(root);

    return 0;
}
