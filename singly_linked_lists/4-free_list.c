#include "lists.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/**
* free_list - free's the list
* @head: pointer to the head of the list
* Return: the list with a new node
*/
void free_list(list_t *head)
{
    list_t *temp;

    while (head != NULL)
    {
        temp = head->next;
	free(head->str);
        free(head);
        head = temp;
    }
}
