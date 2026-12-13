#include <stdio.h>
#include <stdlib.h>

#define MAXN 8
#define MAXTREES 1430                   /* number of BSTs when n = 8 */

struct Node
{
    int data;
    struct Node *left, *right;
};

/* returns every BST that holds the values start..end */
struct Node **generate(int start, int end, int *count)
{
    struct Node **trees = malloc(MAXTREES * sizeof(struct Node *));
    if (trees == NULL)
        exit(1);
    *count = 0;

    if (start > end)
    {
        trees[(*count)++] = NULL;
        return trees;
    }

    for (int i = start; i <= end; i++)      /* i is the root */
    {
        int leftCount, rightCount;
        struct Node **left = generate(start, i - 1, &leftCount);
        struct Node **right = generate(i + 1, end, &rightCount);

        for (int l = 0; l < leftCount; l++)
        {
            for (int r = 0; r < rightCount; r++)
            {
                struct Node *root = malloc(sizeof(struct Node));
                if (root == NULL)
                    exit(1);
                root->data = i;
                root->left = left[l];       /* subtrees are shared */
                root->right = right[r];
                trees[(*count)++] = root;
            }
        }

        free(left);
        free(right);
    }

    return trees;
}

/* prints one tree level by level, without the trailing nulls */
void printTree(struct Node *root)
{
    struct Node *queue[2 * MAXN + 1];
    int front = 0, rear = 0, last = 0;

    queue[rear++] = root;

    while (front < rear)
    {
        struct Node *p = queue[front++];

        if (p != NULL)
        {
            last = front;                   /* position of last real node */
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
    printf("]");
}

int main()
{
    int n, count;

    printf("Enter n (1 to %d): ", MAXN);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAXN)
    {
        printf("Invalid n\n");
        return 1;
    }

    struct Node **trees = generate(1, n, &count);

    printf("[");
    for (int i = 0; i < count; i++)
    {
        if (i > 0)
            printf(",");
        printTree(trees[i]);
    }
    printf("]\n");

    free(trees);

    return 0;
}
