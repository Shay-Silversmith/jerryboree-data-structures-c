#ifndef KEY_VALUE_PAIR_H
#define KEY_VALUE_PAIR_H
#include "Defs.h"

// Definition of the KeyValuePair structure
typedef struct keyValuePair_s *keyValuePair;

// Function prototypes

// Creates a new key-value pair with given key and value
keyValuePair createKeyValuePair(Element key, Element value, CopyFunction copyKey, CopyFunction copyValue,
                                FreeFunction freeKey, FreeFunction freeValue, PrintFunction printKey,
                                PrintFunction printValue, EqualFunction equalKey);

// Destroys the key-value pair and frees memory allocated for both key and value
status destroyKeyValuePair(keyValuePair);

// Displays the value of the key-value pair
status displayValue(keyValuePair);

// Displays the key of the key-value pair
status displayKey(keyValuePair);

// Returns a pointer to the value stored in the key-value pair
Element getValue(keyValuePair);

// Returns a pointer to the key stored in the key-value pair
Element getKey(keyValuePair);

// Checks if the key of the key-value pair is equal to the given key
bool isEqualKey(Element elem, Element otherKey);

#endif // KEY_VALUE_PAIR_H
