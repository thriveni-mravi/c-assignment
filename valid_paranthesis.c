#include <stdio.h>
#include <stdbool.h>

#define MAX 10001

bool isValid(char s[])
{
    char stack[MAX];
    int top = -1;

    for (int i = 0; s[i] != '\0'; i++)
    {
        char ch = s[i];

        if (ch == '(' || ch == '{' || ch == '[')
        {
            stack[++top] = ch;              /* push opening bracket */
        }
        else
        {
            if (top == -1)                  /* nothing to match */
                return false;

            char open = stack[top--];       /* pop */

            if ((ch == ')' && open != '(') ||
                (ch == '}' && open != '{') ||
                (ch == ']' && open != '['))
                return false;
        }
    }

    return top == -1;                       /* stack must be empty */
}

int main()
{
    char s[MAX];

    printf("Enter the bracket string: ");
    scanf("%10000s", s);

    if (isValid(s))
        printf("true\n");
    else
        printf("false\n");

    return 0;
}
