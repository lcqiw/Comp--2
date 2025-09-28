/*
Program: daily 6 reverse linked list
Author: Lina Chishti
Date: october 1st
Time spent: 30 minutes
Purpose: the pyrpose of this program is to reverse linked list and have it printed out.
*/
#include <stdio.h>
#include <stdlib.h>

struct node;
typedef struct node Node;

struct node
{
    int data;
    Node* next;
};


void reverse_print(Node* head);
Node* reverse_list(Node* head);

int main(int argc, char* argv[])
{
    Node* head = NULL;
    int i;
    Node* temp;

    for (i = 0; i < 10; i++)
    {
        temp = (Node*)malloc(sizeof(Node));
        if (temp == NULL)
        {
            printf("Failed to allocate memory\n");
            exit(1);
        }
        temp->data = i;
        temp->next = head;
        head = temp;
    }

    printf("print list in reverse order:\n");
    reverse_print(head);  

    printf("pritn and reverse:\n");
    head = reverse_list(head);  
    temp = head; 

    while (temp != NULL)
    {
        printf("%d\n", temp->data);
        temp = temp->next;
    }

    return 0;
}

void reverse_print(Node* head)
{
    if (head == NULL)
        return;

    reverse_print(head->next); 
    printf("%d\n", head->data); 
}

Node* reverse_list(Node* head)
{
    Node* value = NULL;
    Node* current = head;
    Node* next = NULL;

    while (current != NULL)
    {
        next = current->next;
        current->next = value;
        value = current;
        current = next;
    }

    return value;
}
