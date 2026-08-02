#ifndef MULTI_VALUE_HASH_TABLE_H
#define MULTI_VALUE_HASH_TABLE_H

#include "Defs.h"
#include "LinkedList.h"

typedef struct multiValueHashTable_s *mulValHashTable;

// Function that initializes the multiValueHashTable with the provided functions for key-value handling
mulValHashTable createMultiValueHashTable(CopyFunction copyKey, FreeFunction freeKey, PrintFunction printKey,
                                          CopyFunction copyValue, FreeFunction freeValue, PrintFunction printValue,
                                          EqualFunction equalKey,
                                          EqualFunction equalValue, TransformIntoNumberFunction transformIntoNumber,
                                          int hashNumber);

// Frees the memory allocated for the hash table and its elements and delete them
status destroyMultiValueHashTable(mulValHashTable);

// Adds a key-value pair to the MultiValueHashTable
status addToMultiValueHashTable(mulValHashTable, Element key, Element value);

// Returns a list of all values associated with the key, or NULL if the key does not exist
list lookupInMultiValueHashTable(mulValHashTable, Element key);

// Removes a specific value under a given key from the MultiValueHashTable
status removeFromMultiValueHashTable(mulValHashTable, Element key, Element value);

// Prints all values associated with a specific key in the MultiValueHashTable
status displayMultiValueHashElementsByKey(mulValHashTable, Element key);

#endif /* MULTI_VALUE_HASH_TABLE_H */
