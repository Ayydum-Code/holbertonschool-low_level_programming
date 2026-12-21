#include "hash_tables.h"
#include <stdio.h>

/**
 * hash_table_print - prints a hash table
 * @ht: the hash table
 *
 * Description: prints key/value pairs in array order, then list order.
 * Prints nothing if ht is NULL.
 */
void hash_table_print(const hash_table_t *ht)
{
	unsigned long int i;
	hash_node_t *node;
	char *sep = "";

	if (ht == NULL || ht->array == NULL)
		return;

	printf("{");
	for (i = 0; i < ht->size; i++)
	{
		for (node = ht->array[i]; node != NULL; node = node->next)
		{
			printf("%s'%s': '%s'", sep, node->key, node->value);
			sep = ", ";
		}
	}
	printf("}\n");
}
