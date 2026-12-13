#include <stdio.h>

long long numTrees(int n)
{
    long long dp[20] = {0};
    dp[0] = 1;                          /* empty tree */

    for (int nodes = 1; nodes <= n; nodes++)
        for (int root = 1; root <= nodes; root++)
            dp[nodes] += dp[root - 1] * dp[nodes - root];

    return dp[n];
}

int main()
{
    int n;

    printf("Enter n: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 19)
    {
        printf("n must be from 1 to 19\n");
        return 1;
    }

    printf("Number of unique BSTs: %lld\n", numTrees(n));

    return 0;
}
