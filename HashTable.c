#include "HashTable.h"
#include "LinkedList.h"
#include "KeyValuePair.h"
#include <stdlib.h>
#include <stdio.h>


/** Declaration of an internal helper function
    that will receive a hash table and a key and check the appropriate place for it */
static int mapKey(hashTable, Element key);

/** A function that prints a keyValuePair by using displayValue and displayKey
    we need this function to create a LinkedList of pairs */
static status printKvp(Element elem);

/** A function that shallow copies a keyAndValuePair element into a new element and returns it
   we need this function to create a LinkedList of pairs */
static Element copyKvp(Element elem);

/** A function that destroy two KeyValuePairs
    we need this function to create a LinkedList of pairs */
static status destroyKvp(Element elem);

/** A function that checks equality between two KeyValuePairs. */
static bool isEqualPairs(Element elem, Element other);

/** Structure definition for the hash table. */
struct hashTable_s {
    list *table; // Array of Linked List
    CopyFunction copyKey;
    FreeFunction freeKey;
    PrintFunction printKey;
    CopyFunction copyValue;
    FreeFunction freeValue;
    PrintFunction printValue;
    EqualFunction equalKey;
    TransformIntoNumberFunction transformIntoNumber;
    int htSize; // Size of the hash Table
} hashTable_s;

/** A helper function that calculates the index for a given key using the hash function. */
static int mapKey(hashTable ht, Element key) {
    return ht->transformIntoNumber(key) % ht->htSize;
}

/** Prints a KeyValuePair using the display functions. */
static status printKvp(Element elem) {
    if (!elem) {
        return failure;
    }
    keyValuePair kvp = (keyValuePair) elem;
    if (displayKey(kvp) == failure || displayValue(kvp) == failure) {
        return failure;
    }
    return success;
}

/** Creates a shallow copy of a KeyValuePair element and returns it. */
static Element copyKvp(Element elem) {
    if (!elem) {
        return NULL;
    }
    return elem;
}

/** Frees the resources of a KeyValuePair element. */
static status destroyKvp(Element elem) {
    if (!elem) {
        return failure;
    }
    keyValuePair pairs = (keyValuePair) elem;
    if (destroyKeyValuePair(pairs) == failure) {
        return failure;
    } // Use the KeyValuePair's destroy function
    return success;
}

/** Compares two KeyValuePairs for equality. */
static bool isEqualPairs(Element elem, Element other) {
    if (!elem || !other) return false;
    keyValuePair pair = elem;
    if (isEqualKey(pair, other))
        return true;
    return false;
}

/** Creates a hash table with the specified parameters. */
hashTable createHashTable(CopyFunction copyKey, FreeFunction freeKey, PrintFunction printKey, CopyFunction copyValue,
                          FreeFunction freeValue, PrintFunction printValue, EqualFunction equalKey,
                          TransformIntoNumberFunction transformIntoNumber, int hashNumber) {
    if (hashNumber <= 0) return NULL; // Ensure the hash table size is positive
    if (!copyKey || !freeKey || !printKey || !copyValue || !freeValue || !printValue || !equalKey || !
        transformIntoNumber) {
        return NULL;
    }

    // Alocate memory for the hash table
    hashTable ht = (hashTable) malloc(sizeof(hashTable_s));
    if (!ht) {
        return NULL;
    }
    // Allocate memory for the array of linked lists
    ht->table = (list *) malloc(sizeof(list) * hashNumber);
    if (!ht->table) {
        destroyHashTable(ht);
        return NULL;
    }

    // Initialize each linked list in the array
    for (int i = 0; i < hashNumber; i++) {
        ht->table[i] = createLinkedList(copyKvp, destroyKvp, printKvp, isEqualPairs);
        if (ht->table[i] == NULL) {
            destroyHashTable(ht); // Clean up memory in case of failure
            return NULL;
        }
    }

    // Set the hash table properties
    ht->htSize = hashNumber;
    ht->copyKey = copyKey;
    ht->freeKey = freeKey;
    ht->printKey = printKey;
    ht->copyValue = copyValue;
    ht->freeValue = freeValue;
    ht->printValue = printValue;
    ht->equalKey = equalKey;
    ht->transformIntoNumber = transformIntoNumber;

    return ht; // Return the created hash table
}

/** Frees all resources associated with the hash table. */
status destroyHashTable(hashTable ht) {
    if (!ht) {
        return failure;
    }

    for (int i = 0; i < ht->htSize; i++) {
        if (ht->table[i] != NULL) {
            destroyList(ht->table[i]); // Destroy each linked list
        }
    }
    free(ht->table); // Free the array of linked lists
    free(ht); // Free the hash table structure
    return success;
}

/** Adds a key-value pair to the hash table. */
status addToHashTable(hashTable ht, Element key, Element value) {
    if (!ht || !key || !value) {
        return failure;
    }
    int mapIndex = mapKey(ht, key);

    if (searchByKeyInList(ht->table[mapIndex], key) != NULL) {
        return failure;
    }

    keyValuePair pairToInsert = createKeyValuePair(key, value, ht->copyKey, ht->copyValue, ht->freeKey, ht->freeValue,
                                                   ht->printKey, ht->printValue, ht->equalKey);
    if (!pairToInsert) {
        return failure;
    }

    if (appendNode(ht->table[mapIndex], pairToInsert) != success) {
        destroyKeyValuePair(pairToInsert);
        return failure;
    }
    return success;
}

/** Retrieves the value associated with a key in the hash table. */
Element lookupInHashTable(hashTable ht, Element key) {
    if (!ht || !key) return NULL;

    int mapIndex = mapKey(ht, key); // Calculate the index

    keyValuePair pair = searchByKeyInList(ht->table[mapIndex], key);
    if (!pair) {
        return NULL;
    }
    Element elem = getValue(pair);
    if (!elem) return NULL;

    return elem;
}

/** Removes a key-value pair from the hash table. */
status removeFromHashTable(hashTable ht, Element key) {
    if (!ht || !key) return failure;

    int mapIndex = mapKey(ht, key);
    keyValuePair pair = searchByKeyInList(ht->table[mapIndex], key);
    if (!pair) return failure; //  Return failure if the key does not exist
    return deleteNode(ht->table[mapIndex], getKey(pair)); // Delete the node
}

/** Prints all key-value pairs in the hash table. */
status displayHashElements(hashTable ht) {
    if (!ht) return failure;

    for (int i = 0; i < ht->htSize; i++) {
        displayList(ht->table[i]); // Display each linked list
    }
    return success;
}
