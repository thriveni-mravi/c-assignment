#include <stdio.h>
#include <string.h>

#define MAX 30005

int longestValidParentheses(char s[])
{
    int stack[MAX];
    int top = 0, best = 0;

    stack[0] = -1;                      /* base index */

    for (int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == '(')
        {
            stack[++top] = i;           /* push index of '(' */
        }
        else
        {
            top--;                      /* pop */

            if (top == -1)
                stack[++top] = i;       /* new base index */
            else if (i - stack[top] > best)
                best = i - stack[top];
        }
    }

    return best;
}

int main()
{
    char s[MAX] = "";

    printf("Enter the parentheses string: ");
    if (fgets(s, sizeof(s), stdin) != NULL)
        s[strcspn(s, "\r\n")] = '\0';

    printf("%d\n", longestValidParentheses(s));

    return 0;
}
