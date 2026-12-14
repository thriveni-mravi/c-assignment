#include <stdio.h>

#define MAX 100000

int nums[MAX], dq[MAX];             /* dq stores indices */

void maxSlidingWindow(int n, int k)
{
    int front = 0, rear = 0;        /* queue is dq[front] .. dq[rear - 1] */

    printf("[");
    for (int i = 0; i < n; i++)
    {
        /* remove the index that has left the window */
        if (front < rear && dq[front] <= i - k)
            front++;

        /* remove smaller elements from the rear */
        while (front < rear && nums[dq[rear - 1]] <= nums[i])
            rear--;

        dq[rear++] = i;

        if (i >= k - 1)             /* window is full */
        {
            if (i > k - 1)
                printf(",");
            printf("%d", nums[dq[front]]);
        }
    }
    printf("]\n");
}

int main()
{
    int n, k;

    printf("Enter size of array: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX)
        return 1;

    printf("Enter the elements: ");
    for (int i = 0; i < n; i++)
        if (scanf("%d", &nums[i]) != 1)
            return 1;

    printf("Enter window size k: ");
    if (scanf("%d", &k) != 1 || k < 1 || k > n)
        return 1;

    printf("Max sliding window: ");
    maxSlidingWindow(n, k);

    return 0;
}
