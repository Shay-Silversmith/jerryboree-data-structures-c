#include "HashTable.h"
#include "Defs.h"
#include <assert.h>

// Mock Functions for Testing
Element copyString(Element elem) {
    if (!elem) return NULL;
    char *str = (char *)elem;
    char *copy = (char *)malloc(strlen(str) + 1);
    strcpy(copy, str);
    return copy;
}

status freeString(Element elem) {
    if (!elem) return failure;
    free((char *)elem);
    return success;
}

status printString(Element elem) {
    if (!elem) return failure;
    printf("%s", (char *)elem);
    return success;
}

bool compareStrings(Element elem1, Element elem2) {


    if (!elem1 || !elem2) {
        printf("Error: One of the elements is NULL (elem1=%p, elem2=%p)\n", elem1, elem2);
        return false;
    }

    return strcmp((char *)elem1, (char *)elem2) == 0;
}

int stringToIntHash(Element elem) {
    if (!elem) return 0;
    char *str = (char *)elem;
    int hash = 0;
    while (*str) {
        hash += *str; // Sum ASCII values of characters
        str++;
    }
    return hash;
}

// Test Functions
void testCreateDestroyHashTable() {
    printf("Running testCreateDestroyHashTable...\n");
    hashTable ht = createHashTable(copyString, freeString, printString, copyString, freeString, printString, compareStrings, stringToIntHash, 5);
    assert(ht != NULL);
    // assert(ht->hashNumber == 5);
    assert(destroyHashTable(ht) == success);
    printf("Passed testCreateDestroyHashTable\n");
}

void testAddToHashTable() {
    printf("Running testAddToHashTable...\n");
    hashTable ht = createHashTable(copyString, freeString, printString, copyString, freeString, printString, compareStrings, stringToIntHash, 5);
    assert(addToHashTable(ht, "key1", "value1") == success);
    //assert(addToHashTable(ht, "key2", "value2") == success);
    // displayHashElements(ht);
    assert(addToHashTable(ht, "key1", "value2") == failure); // Duplicate key
    assert(addToHashTable(ht, "key3", "value3") == success);
    assert(destroyHashTable(ht) == success);
    printf("Passed testAddToHashTable\n");
}

void testLookupInHashTable() {
    printf("Running testLookupInHashTable...\n");
    hashTable ht = createHashTable(copyString, freeString, printString, copyString, freeString, printString, compareStrings, stringToIntHash, 5);
    addToHashTable(ht, "key1", "value1");
    addToHashTable(ht, "key2", "value2");

    Element value = lookupInHashTable(ht, "key1");
    assert(value != NULL && strcmp((char *)value, "value1") == 0);

    value = lookupInHashTable(ht, "key3"); // Non-existent key
    assert(value == NULL);

    assert(destroyHashTable(ht) == success);
    printf("Passed testLookupInHashTable\n");
}

void testRemoveFromHashTable() {
    printf("Running testRemoveFromHashTable...\n");
    hashTable ht = createHashTable(copyString, freeString, printString, copyString, freeString, printString, compareStrings, stringToIntHash, 5);
    addToHashTable(ht, "key1", "value1");
    addToHashTable(ht, "key2", "value2");

    // displayHashElements(ht);

    assert(removeFromHashTable(ht, "key1") == success);
    assert(lookupInHashTable(ht, "key1") == NULL);

    assert(removeFromHashTable(ht, "key3") == failure); // Non-existent key
    assert(destroyHashTable(ht) == success);
    printf("Passed testRemoveFromHashTable\n");
}

void testDisplayHashElements() {
    printf("Running testDisplayHashElements...\n");
    hashTable ht = createHashTable(copyString, freeString, printString, copyString, freeString, printString, compareStrings, stringToIntHash, 5);
    addToHashTable(ht, "key1", "value1");
    addToHashTable(ht, "key2", "value2");

    assert(displayHashElements(ht) == success); // Should print all elements in the hash table

    assert(destroyHashTable(ht) == success);
    printf("Passed testDisplayHashElements\n");
}

int main() {
    testCreateDestroyHashTable();
    testAddToHashTable();
    testLookupInHashTable();
    testRemoveFromHashTable();
    testDisplayHashElements();
    printf("All tests passed successfully!\n");
    return 0;
}
