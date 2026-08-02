#include <stdio.h>
#include <stdlib.h>
#include "LinkedList.h"


// Definition of the Node structure
typedef struct node_l {
    Element data; // Data stored in the node
    struct node_l *next; // Pointer to the next node in the list
} Node;

// Definition of the linked list structure
struct linkedList {
    Node *head; // Pointer to the first node in the list
    int length;
    CopyFunction copy;
    FreeFunction free;
    PrintFunction print;
    EqualFunction isEqual;
};

/** this function initializes a new node */
static Node *initNode(Element elem);

/** Creates a new linked list */
list createLinkedList(CopyFunction copyFunc, FreeFunction freeFunc, PrintFunction printFunc, EqualFunction isEqual) {
    if (!copyFunc || !freeFunc) return NULL;

    // Allocate memory for the list
    list lst = (list) malloc(sizeof(struct linkedList));
    if (!lst) {
        return NULL;
    }

    // Initialize list fields
    lst->head = NULL; // Initially, the list is empty
    lst->length = 0;
    lst->copy = copyFunc;
    lst->free = freeFunc;
    lst->print = printFunc;
    lst->isEqual = isEqual;

    return lst;
}

/** Initializes a new node with the given element. */
static Node *initNode(Element elem) {
    Node *node = (Node *) malloc(sizeof(Node)); // Allocate memory for the node
    if (node == NULL)
        return NULL;
    node->data = elem; // Store the element
    node->next = NULL; // Initialize the next pointer to NULL
    return node;
}

/** Destroys the linked list, freeing all allocated memory. */
status destroyList(list lst) {
    if (!lst) return failure;
    Node *current = lst->head;

    while (current) {
        Node *temp = current;
        current = current->next;
        lst->free(temp->data);
        free(temp);
    }

    free(lst);
    return success;
}

/** Appends a new element to the linked list */
status appendNode(list lst, Element elem) {
    if (!lst || !elem) return failure;

    Element newElem = lst->copy(elem); // Create a copy of the element
    if (!newElem) return failure;

    Node *newNode = initNode(newElem); // Create a new node for the element
    if (!newNode) return failure;

    if (lst->head == NULL) {
        lst->head = newNode;
    } else
        {
        Node *current = lst->head;
        while (current->next) {
            current = current->next; // Traverse to the end of the list
        }
        current->next = newNode;
    }
    lst->length++;
    return success;
}

/** Removes a node with the specified element from the linked list. */
status deleteNode(list lst, Element elem) {
    if (!lst || !elem) return failure;

    Node *current = lst->head;
    Node *previous = NULL;

    while (current) {
        if (lst->isEqual(current->data, elem)) {
            // Element found
            if (previous) {
                previous->next = current->next; // Skip the current node
            } else {
                lst->head = current->next; // Update head if the first node is removed
            }
            lst->free(current->data); // Free the node data
            free(current); // Free the node
            lst->length--; // Decrement the list length
            return success;
        }
        previous = current;
        current = current->next;
    }
    return failure; // Element not found
}

/** Prints all the elements in the linked list */
status displayList(list lst) {
    if (!lst) return failure;

    Node *current = lst->head;

    while (current) {
        lst->print(current->data); // Print the data of the current node
        current = current->next; // Move to the next node
    }
    return success;
}

/** Gets the data stored in the node at the given index */
Element getDataByIndex(list lst, int index) {
    if (!lst || index < 1 || index > lst->length) return NULL;

    Node *current = lst->head;
    for (int i = 1; i < index; i++) {
        current = current->next;
    }
    return current->data;
}

/** Gets the number of elements in the linked list */
int getLengthList(list lst) {
    if (!lst) return 0;
    return lst->length;
}

/** Searches for a node containing a value matching the given key */
Element searchByKeyInList(list lst, Element key) {
    if (!lst || !key) {
        return NULL;
    }
    Node *current = lst->head;
    while (current != NULL) {
        if (lst->isEqual(current->data, key) == true) {
            // Check if the element matches the key
            return current->data;
        }
        current = current->next; // Move to the next node
    }
    return NULL; // No match found
}
