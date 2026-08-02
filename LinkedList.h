#ifndef _LIST_H
#define _LIST_H
#include "Defs.h"

// Definition of the linked list structure
typedef struct linkedList *list;

// Function prototypes
// Creates a new linked list
list createLinkedList(CopyFunction copyFunc, FreeFunction freeFunc, PrintFunction printFunc, EqualFunction isEqual);

// Clean destroy of the list
status destroyList(list);

// Appends a new element to the linked list.
status appendNode(list, Element);

// Remove Node from the linked list
status deleteNode(list, Element);

// Prints all the elements in the linked list.
status displayList(list);

// Get the data in the Node by index
Element getDataByIndex(list, int index);

// Get the length of the list
int getLengthList(list);

// Checks whether a Node exists that contains a value that contains the same part as the one received.
Element searchByKeyInList(list, Element);

#endif // _LIST_H
