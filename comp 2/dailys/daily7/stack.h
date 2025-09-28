/**********************************************************************
Program: Daily 7th
Author: Lina Chishti
Date: dec 1 st
Time spent: 2 hours
Purpose: The program uses a stack to verify if a string of parentheses, 
brackets, and braces is balanced by ensuring that each opening bracket 
has a matching closing bracket in the correct order and proper nesting.
***********************************************************************/
#ifndef STACK_H
#define STACK_H

struct stack 
{
    char data;               
    struct stack* next;      
};
struct stack* stack_push(struct stack *top, char value);
struct stack* stack_push(struct stack *temp1,char temp2);
struct stack* stack_pop(struct stack *temp1,char *temp2);

void stack_init_defualt(struct stack* temp);

int stack_empty(struct stack *temp);
int check_matching(char Lift_Side, char Right_Side);
int check_Balance(char expression[]);


#endif
