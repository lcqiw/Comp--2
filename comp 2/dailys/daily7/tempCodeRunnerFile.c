#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

int check_balance(const char* expression) 
{
    struct stack* top = NULL; 
    char popped_char;

    for (int i = 0; expression[i] != '\0'; i++)
     {
        if (expression[i] == '(' || expression[i] == '[' || expression[i] == '{')
         {
            top = stack_push(top, expression[i]); 
        } else if (expression[i] == ')' || expression[i] == ']' || expression[i] == '}')
         {
            if (stack_empty(top))
            {
                return 0; 
            }
            top = stack_pop(top, &popped_char); 
            if (!check_matching(popped_char, expression[i]))
            {
                return 0; 
            }
        }
    }

    return stack_empty(top);
}

int main(int argc, char* argv[]) 
{
    printf("please enter characters;\n");
    int n;
    scanf("%d", &n); 

    printf("output:\n");
    char expression[100000]; 
    for (int i = 0; i < n; i++) 
    {
        scanf("%s", expression);
        printf("%s\n", expression); 
        if (check_balance(expression))
        {
            printf("Yes\n");
        } 
        else 
        {
            printf("No\n");
        }
    }

    return 0;
}
