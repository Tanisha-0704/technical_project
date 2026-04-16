#include <stdio.h>
#include <ctype.h>   // for isalnum()

/* STEP-1: Create stack to store operators */
char stack[50];
int top = -1;

/* STEP-2: Push operation (insert element into stack) */
void push(char ch)
{
    top++;
    stack[top] = ch;
}

/* STEP-3: Pop operation (remove element from stack) */
char pop()
{
    char ch = stack[top];
    top--;
    return ch;
}

/* STEP-4: Function to define operator precedence */
int priority(char ch)
{
    if (ch == '+' || ch == '-')
        return 1;       // low priority
    if (ch == '*' || ch == '/')
        return 2;       // high priority
    return 0;
}

int main()
{
    /* STEP-5: Declare infix and postfix expressions */
    char infix[50], postfix[50];
    int i, j = 0;

    /* STEP-6: Take infix expression input */
    printf("Enter infix expression: ");
    scanf("%s", infix);

    /* STEP-7: Scan infix expression character by character */
    for (i = 0; infix[i] != '\0'; i++)
    {
        /* STEP-8: If operand, add directly to postfix */
        if (isalnum(infix[i]))
        {
            postfix[j++] = infix[i];
        }

        /* STEP-9: If left bracket, push into stack */
        else if (infix[i] == '(')
        {
            push(infix[i]);
        }

        /* STEP-10: If right bracket, pop until '(' */
        else if (infix[i] == ')')
        {
            while (stack[top] != '(')
            {
                postfix[j++] = pop();
            }
            pop(); // remove '(' from stack
        }

        /* STEP-11: If operator */
        else
        {
            /* Pop operators with higher or equal priority */
            while (top != -1 && priority(stack[top]) >= priority(infix[i]))
            {
                postfix[j++] = pop();
            }
            /* Push current operator */
            push(infix[i]);
        }
    }

    /* STEP-12: Pop remaining operators from stack */
    while (top != -1)
    {
        postfix[j++] = pop();
    }

    /* STEP-13: End postfix string and display result */
    postfix[j] = '\0';
    printf("Postfix expression: %s", postfix);

    return 0;
}
