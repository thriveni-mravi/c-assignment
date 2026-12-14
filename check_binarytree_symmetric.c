#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX 2005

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
    struct Node *queue[MAX];
    int front = 0, rear = 0;
    char s[20];

    if (n == 0 || scanf("%19s", s) != 1)
        return NULL;

    struct Node *root = newNode(s);
    if (root == NULL)
        return NULL;
    queue[rear++] = root;

    int i = 1;
    while (front < rear && i < n)
    {
        struct Node *parent = queue[front++];

        if (i < n && scanf("%19s", s) == 1)     /* left child */
        {
            i++;
            parent->left = newNode(s);
            if (parent->left != NULL)
                queue[rear++] = parent->left;
        }

        if (i < n && scanf("%19s", s) == 1)     /* right child */
        {
            i++;
            parent->right = newNode(s);
            if (parent->right != NULL)
                queue[rear++] = parent->right;
        }
    }

    return root;
}

/* checks whether two subtrees are mirror images */
bool isMirror(struct Node *a, struct Node *b)
{
    if (a == NULL && b == NULL)
        return true;

    if (a == NULL || b == NULL)
        return false;

    return a->data == b->data &&
           isMirror(a->left, b->right) &&
           isMirror(a->right, b->left);
}

int main()
{
    int n;

    printf("Enter number of values (including null): ");
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX)
        return 1;

    printf("Enter the values in level order: ");
    struct Node *root = buildTree(n);

    if (root == NULL || isMirror(root->left, root->right))
        printf("true\n");
    else
        printf("false\n");

    return 0;
}
