#include <stdio.h>

#define MAX 100000

int nums[MAX];
int maxq[MAX], minq[MAX];           /* both store indices */

int longestSubarray(int n, int limit)
{
    int maxFront = 0, maxRear = 0;
    int minFront = 0, minRear = 0;
    int left = 0, best = 0;

    for (int right = 0; right < n; right++)
    {
        /* maxq keeps values in decreasing order */
        while (maxFront < maxRear && nums[maxq[maxRear - 1]] <= nums[right])
            maxRear--;
        maxq[maxRear++] = right;

        /* minq keeps values in increasing order */
        while (minFront < minRear && nums[minq[minRear - 1]] >= nums[right])
            minRear--;
        minq[minRear++] = right;

        /* shrink the window while max - min is too large */
        while ((long long)nums[maxq[maxFront]] - nums[minq[minFront]] > limit)
        {
            left++;
            if (maxq[maxFront] < left)
                maxFront++;
            if (minq[minFront] < left)
                minFront++;
        }

        if (right - left + 1 > best)
            best = right - left + 1;
    }

    return best;
}

int main()
{
    int n, limit;

    printf("Enter size of array: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX)
        return 1;

    printf("Enter the elements: ");
    for (int i = 0; i < n; i++)
        if (scanf("%d", &nums[i]) != 1)
            return 1;

    printf("Enter limit: ");
    if (scanf("%d", &limit) != 1 || limit < 0)
        return 1;

    printf("Longest subarray size: %d\n", longestSubarray(n, limit));

    return 0;
}
