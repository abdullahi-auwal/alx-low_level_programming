#include "hash_tables.h"
#include <string.h>
#include <stdlib.h>

/**
 * hash_table_set - adds an element to the hash table
 * @ht: the hash table you want to add or update to
 * @key: the key
 * @value: the value associated with the key
 *
 * Return: 1 if it succeeded, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	hash_node_t *node, *tmp;
	unsigned long int index;

	if (ht == NULL)
		return (0);
	if (key == NULL || key[0] == '\0')
		return (0);
	if (value == NULL)
		return (0);

	node = malloc(sizeof(hash_node_t));
	if (node == NULL)
		return (0);
	node->key = strdup(key);
	node->value = strdup(value);
	node->next = NULL;

	index = key_index((const unsigned char *)key, ht->size);
	if (ht->array[index] == NULL)
	{
		ht->array[index] = node;
	}
	else
	{
		if (strcmp(ht->array[index]->key, node->key) == 0)
		{
			free(ht->array[index]->value);
			ht->array[index]->value = node->value;
			free(node->key);
			free(node->value);
			free(node);
			return (1);
		}
		tmp = ht->array[index];
		ht->array[index] = node;
		node->next = tmp;
	}
	return (1);
}
