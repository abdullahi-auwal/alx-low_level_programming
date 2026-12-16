#include "hash_tables.h"

/**
 * key_index - returns the index at which the key/value should be stored
 * @key: the key
 * @size: size of the array of the hash table
 *
 * Return: the index of the key
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	unsigned long int index;

	index = hash_djb2(key) % size;
	return (index);
}
