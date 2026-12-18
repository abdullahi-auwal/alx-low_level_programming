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
	hash_node_t *tmp;
	unsigned long int index;
	char *nval;

	if (ht == NULL)
		return (0);
	if (key == NULL || key[0] == '\0')
		return (0);
	if (value == NULL)
		return (0);

	index = key_index((unsigned const char *)key, ht->size);
	tmp = ht->array[index];
	while (tmp != NULL)
	{
		if (strcmp(tmp->key, key) == 0)
		{
			nval = strdup(value);
			if (nval == NULL)
				return (0);
			free(tmp->value);
			tmp->value = nval;
			return (1);
		}
		tmp = tmp->next;
	}
	if ((add_new_node(ht, key, value, index)) == 0)
		return (0);
	return (1);
}

/***
 * add_new_node - add a new node to a bucket
 * @ht: the table
 * @key: the key
 * @value: the value
 * @index: the index of the bucket
 *
 * Return: 1 if successful, 0 otherwise
 */
int add_new_node(hash_table_t *ht, const char *key,
		const char *value, unsigned long int index)
{
	hash_node_t *node, *tmp;

	node = malloc(sizeof(hash_node_t));
	if (node == NULL)
		return (0);

	node->key = strdup(key);
	if (node->key == NULL)
	{
		free(node);
		return (0);
	}
	node->value = strdup(value);
	if (node->value == NULL)
	{
		free(node->key);
		free(node->value);
		free(node);
		return (0);
	}

	tmp = ht->array[index];
	ht->array[index] = node;
	node->next = tmp;
	return (1);
}
