/**********************************************************************
Program: Daily 7th
Author: Lina Chishti
Date: dec 1 st
Time spent: 2 hours
Purpose: The program uses a stack to verify if a string of parentheses, 
brackets, and braces is balanced by ensuring that each opening bracket 
has a matching closing bracket in the correct order and proper nesting.
***********************************************************************/
#include <stdlib.h>
#include <stdio.h>
#include "stack.h"

struct stack* stack_push(struct stack *top, char value)
{
    struct stack* new_node = (struct stack*)malloc(sizeof(struct stack));
    if (new_node == NULL)
    {
        printf("failed to allocate\n");
        exit(1);
    }
    new_node->data = value;
    new_node->next = top;
    return new_node;
}

int stack_empty(struct stack *top)
{
    return top == NULL;
}

struct stack* stack_pop(struct stack *top, char *popped_value) 
{
    if (top == NULL) 
    {
        printf("Stack failed\n");
        exit(1);
    }
    *popped_value = top->data;
    struct stack* temp = top;
    top = top->next;
    free(temp);
    return top;
}

int check_matching(char left, char right) 
{
    return (left == '(' && right == ')') ||
           (left == '[' && right == ']') ||
           (left == '{' && right == '}');
}

int check_Balance(char expression[]) 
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

