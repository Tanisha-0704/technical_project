#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Stack for operators */
char stack[50];
int top = -1;

/* Push */
void push(char ch)
{
    top++;
    stack[top] = ch;
}

/* Pop */
char pop()
{
    char ch = stack[top];
    top--;
    return ch;
}

/* Priority / Precedence */
int priority(char ch)
{
    if (ch == '+' || ch == '-')
        return 1;
    if (ch == '*' || ch == '/')
        return 2;
    if (ch == '^')
        return 3;
    return 0;
}

/* Reverse string */
void reverse(char exp[])
{
    int i, j;
    char temp;
    for (i = 0, j = strlen(exp) - 1; i < j; i++, j--)
    {
        temp = exp[i];
        exp[i] = exp[j];
        exp[j] = temp;
    }
}

/* Swap brackets */
void swapBrackets(char exp[])
{
    for (int i = 0; exp[i] != '\0'; i++)
    {
        if (exp[i] == '(')
            exp[i] = ')';
        else if (exp[i] == ')')
            exp[i] = '(';
    }
}

int main()
{
    char infix[50], prefix[50], postfix[50];
    int i, j = 0;

    printf("Enter infix expression: ");
    scanf("%s", infix);

    /* STEP-1: Reverse infix */
    reverse(infix);

    /* STEP-2: Swap brackets */
    swapBrackets(infix);

    /* STEP-3: Infix to Postfix on modified expression */
    for (i = 0; infix[i] != '\0'; i++)
    {
        /* Operand */
        if (isalnum(infix[i]))
        {
            postfix[j++] = infix[i];
        }

        /* Left bracket */
        else if (infix[i] == '(')
        {
            push(infix[i]);
        }

        /* Right bracket */
        else if (infix[i] == ')')
        {
            while (top != -1 && stack[top] != '(')
            {
                postfix[j++] = pop();
            }
            pop(); // remove '('
        }

        /* Operator */
        else
        {
            while (top != -1 && priority(stack[top]) > priority(infix[i]))
            {
                postfix[j++] = pop();
            }
            push(infix[i]);
        }
    }

    /* Pop remaining operators */
    while (top != -1)
    {
        postfix[j++] = pop();
    }

    postfix[j] = '\0';

    /* STEP-4: Reverse postfix to get prefix */
    strcpy(prefix, postfix);
    reverse(prefix);

    printf("Prefix expression: %s\n", prefix);

    return 0;
}
