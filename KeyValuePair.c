#include <stdio.h>
#include <stdlib.h>
#include "KeyValuePair.h"

// Definition of the KeyValuePair structure
struct keyValuePair_s {
    Element key; // The key stored in the pair
    Element value; // The value stored in the pair
    CopyFunction copyKey;
    CopyFunction copyValue;
    FreeFunction freeKey;
    FreeFunction freeValue;
    PrintFunction printKey;
    PrintFunction printValue;
    EqualFunction equalKey; // Function to compare keys
} KeyValuePair;

/** Creates a new key-value pair with given key and value */
keyValuePair createKeyValuePair(Element key, Element value, CopyFunction copyKey,
                                CopyFunction copyValue, FreeFunction freeKey, FreeFunction freeValue,
                                PrintFunction printKey, PrintFunction printValue, EqualFunction equalKey) {

    if (!key || !value || !copyKey || !copyValue || !freeKey || !freeValue) return NULL;

    // Allocate memory for the new key-value pair
    keyValuePair kvp = (keyValuePair)malloc(sizeof(struct keyValuePair_s));
    if (!kvp) return NULL;

    // Set function pointers
    kvp->copyKey = copyKey;
    kvp->freeKey = freeKey;
    kvp->printKey = printKey;
    kvp->copyValue = copyValue;
    kvp->freeValue = freeValue;
    kvp->printValue = printValue;
    kvp->equalKey = equalKey;
    kvp->key = copyKey(key);
    kvp->value = value;

    if (kvp->key == NULL) {
      kvp->value = NULL;
      destroyKeyValuePair(kvp); // Free the kvp structure if key copy fails
        return NULL;
    }

    // Copy the key and value
    kvp->value = copyValue(value);
     if (kvp->value == NULL) {
        destroyKeyValuePair(kvp); // Free the copied key if value copy fails
        return NULL;
    }
    return kvp;
}

/** Destroys the key-value pair and frees memory allocated for both key and value */
status destroyKeyValuePair(keyValuePair kvp) {
    if (!kvp) return failure;

    // Free the key and value using their respective free function
    if(kvp->key){
      kvp->freeKey(kvp->key);
    }
    if(kvp->value){
      kvp->freeValue(kvp->value);
    }

    // Free the key-value pair structure itself
    free(kvp);
    return success;
}

// Displays the value of the key-value pair
status displayValue(keyValuePair kvp) {
    if (!kvp || !kvp->value) return failure;
    kvp->printValue(kvp->value);
    return success;
}

// Displays the key of the key-value pair
status displayKey(keyValuePair kvp){
    if (!kvp) return failure;
    kvp->printKey(kvp->key);
    return success;
}

// Returns a pointer to the value stored in the key-value pair
Element getValue(keyValuePair kvp) {
    if (!kvp) return NULL;
    return kvp->value;
}

// Returns a pointer to the key stored in the key-value pair
Element getKey(keyValuePair kvp) {
    if (!kvp) return NULL;
    return kvp->key;
}

// Checks if the key of the key-value pair is equal to the given key
bool isEqualKey(Element elem, Element otherKey) {
    if (!elem || !otherKey) return false;
    keyValuePair pKey = (keyValuePair)elem;
    return pKey->equalKey(pKey->key, otherKey);
}