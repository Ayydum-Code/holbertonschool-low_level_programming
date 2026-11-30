#include "lists.h"
#include <stdlib.h>
#include <stdio.h>

/**
* list_len - prints all elements of a list_t list
* @h: pointer to the head of the list
*
* Return: the number of nodes
*/
size_t list_len(const list_t *h)
{
	size_t x = 0;

	while (h != NULL)
	{
		h = h->next;
		x++;
	}
	return (x);
}
