#include "MultiValueHashTable.h"
#include "LinkedList.h"
#include "HashTable.h"
#include <stdlib.h>
#include <stdio.h>


/** this Wrapper function receives a linked list shallow copies it and returns its copy
* we need this function to create a LinkedList
* the shallow copy is because we want to add to the actual link list and not to its copy
* also the elements inside the linked list will be copied using the copy functions */
Element copyLinkedList(Element elem);

/** this Wrapper function for destroyList to match the FreeFunction signature.
 * we need this function to destroy a LinkedList
 * Returns the status of the destroy operation. */
status destroyListWrapper(Element elem);

/** this Wrapper function for displayList to match the PrintFunction signature.
 * we need this function to display a LinkedList
 * Always returns success after printing. */
status displayListWrapper(Element elem);

// Definition of the MultiValueHashTable structure
struct multiValueHashTable_s {
    hashTable ht;
    CopyFunction copyVal;
    FreeFunction freeVal;
    EqualFunction equalVal;
    PrintFunction printVal;
    PrintFunction printKey;
};

// Wrapper function: creates a shallow copy of a linked list
Element copyLinkedList(Element elem) {
    if (!elem) {
        return NULL;
    }
    list copyList = (list)elem;
    return copyList;
}

// Wrapper function: destroys a linked list
status destroyListWrapper(Element elem) {
    if (!elem) {
        return failure;
    }
    return destroyList((list)elem);
}

// Wrapper function: displays a linked list
status displayListWrapper(Element elem) {
    if (!elem) {
        return failure;
    }
    displayList((list)elem);
    return success;
}

/** Creates a new MultiValueHashTable */
mulValHashTable createMultiValueHashTable(CopyFunction copyKey, FreeFunction freeKey, PrintFunction printKey,
                                          CopyFunction copyValue, FreeFunction freeValue, PrintFunction printValue,
                                          EqualFunction equalKey, EqualFunction equalVal, TransformIntoNumberFunction transformIntoNumber,
                                          int hashNumber) {
    if (!copyKey || !freeKey || !printKey || !copyValue || !freeValue || !printValue || !equalKey || !equalVal || !transformIntoNumber || hashNumber <= 0) {
        return NULL;
    }

    // Allocate memory for the MultiValueHashTable structure
    mulValHashTable mvht = (mulValHashTable)malloc(sizeof(struct multiValueHashTable_s));
    if (!mvht) {
        return NULL;
    }

    mvht->printKey = printKey;
    mvht->copyVal = copyValue;
    mvht->printVal = printValue;
    mvht->freeVal = freeValue;
    mvht->equalVal = equalVal;

    // Initialize the hash table
    mvht->ht = createHashTable(copyKey, freeKey, printKey, copyLinkedList, destroyListWrapper, displayListWrapper, equalKey, transformIntoNumber, hashNumber);
    if (!mvht->ht) {
        destroyMultiValueHashTable(mvht);
        return NULL;
    }
    return mvht;
}

/** Destroys the MultiValueHashTable and frees all allocated memory. */
status destroyMultiValueHashTable(mulValHashTable mvht) {
    if (!mvht) {
        return failure;
    }
    if(destroyHashTable(mvht->ht) != success) return failure;
    free(mvht);
    return success;
}

/** Adds a key-value pair to the MultiValueHashTable */
status addToMultiValueHashTable(mulValHashTable mvht, Element key, Element value) {
    if (!mvht || !key || !value) {
        return failure;
    }

    Element mappedKeyList = lookupInHashTable(mvht->ht, key); // Check for an existing list for the key

    if (mappedKeyList != NULL){
        if (appendNode(mappedKeyList, value) != success) {
            return failure;
        }
    }else {
        // Create a new linked list for the key
        list valuesList = createLinkedList(mvht->copyVal, mvht->freeVal, mvht->printVal, mvht->equalVal);
        if (!valuesList) {
            return failure;
        }
        if(appendNode(valuesList, value) != success){
            destroyList(valuesList);
            return failure;
        }
        if (addToHashTable(mvht->ht, key, valuesList) == failure){
            destroyList(valuesList);
            return failure;
        }
    }
    return success;
}


/** Looks up all values mapped to a given key in the MultiValueHashTable */
list lookupInMultiValueHashTable(mulValHashTable mvht, Element key) {
    if (!mvht || !key) {
        return NULL;
    }
    return lookupInHashTable(mvht->ht, key);
}

/** Removes a specific value under a given key from the MultiValueHashTable */
status removeFromMultiValueHashTable(mulValHashTable mvht, Element key, Element value) {
    if (!mvht || !key || !value) {
        return failure;
    }

    list mappedKeyList = (list)lookupInHashTable(mvht->ht, key);
    if (!mappedKeyList) {
        return failure;
    }

    if (deleteNode(mappedKeyList, value) != success) {
        return failure;
    }

    // Remove the key from the hash table if the list is empty
    if (getLengthList(mappedKeyList) == 0) {
        return removeFromHashTable(mvht->ht, key);
    }

    return success;
}

/** Displays all values associated with a specific key in the MultiValueHashTable */
status displayMultiValueHashElementsByKey(mulValHashTable mvht, Element key) {
    if (!mvht || !key) {
        return failure;
    }

    Element ListValues = lookupInMultiValueHashTable(mvht, key);
    if (!ListValues) {
        return failure;
    }

    mvht->printKey(key);
    displayList(ListValues);
    return success;
}
