#include "lists.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/**
* add_node_end - adds a new node to end
* @head: double pointer to the head of the list
* @str: the string variable
* Return: the list with a new node
*/
list_t *add_node_end(list_t **head, const char *str)
{
	int x = 0;
	list_t *new = malloc(sizeof(list_t));
	list_t *temp;

	if (new == NULL)
	{
		return (NULL);
	}

	new->str = strdup(str);
	if (new->str == NULL)
	{
		free(new);
		return (NULL);
	}
	while (str[x] != '\0')
	{
		x++;
	}

	new->len = x;
	new->next = NULL;

	if (*head == NULL)
	{
		*head = new;
	}
	else
	{
		temp = *head;
		while (temp->next != NULL)
			temp = temp->next;
		temp->next = new;
	}

	return (new);
}
