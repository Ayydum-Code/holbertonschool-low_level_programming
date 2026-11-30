#include "lists.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/**
* add_node - adds a new node to beginning
* @head: double pointer to the head of the list
* @str: the string variable
* Return: the list with a new node
*/
list_t *add_node(list_t **head, const char *str)
{
	int x = 0;

	list_t *new = malloc(sizeof(list_t));
	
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
	new->next = *head;
	*head = new;

return (new);
}
