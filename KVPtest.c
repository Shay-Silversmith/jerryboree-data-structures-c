// #include "KeyValuePair.h"
// #include "Defs.h"
// #include <stdio.h>
// #include <stdlib.h>
// #include <assert.h>
//
// // Mock Functions
// Element copyString(Element elem) {
//     if (!elem) return NULL;
//     char *str = (char *)elem;
//     char *copy = (char *)malloc(strlen(str) + 1);
//     strcpy(copy, str);
//     return copy;
// }
//
// status freeString(Element elem) {
//     if (!elem) return failure;
//     free((char *)elem);
//     return success;
// }
//
// status printString(Element elem) {
//     if (!elem) return failure;
//     printf("%s", (char *)elem);
//     return success;
// }
//
// bool compareStrings(Element elem1, Element elem2) {
//     if (!elem1 || !elem2) return false;
//     return strcmp((char *)elem1, (char *)elem2) == 0;
// }
//
// // Test Functions
// void testCreateKeyValuePair() {
//     printf("Running testCreateKeyValuePair...\n");
//     KeyValuePair kvp = createKeyValuePair("key", "value", copyString, freeString, printString, copyString, freeString, printString, compareStrings);
//     assert(kvp != NULL);
//     assert(strcmp((char *)getKey(kvp), "key") == 0);
//     assert(strcmp((char *)getValue(kvp), "value") == 0);
//     destroyKeyValuePair(kvp);
//     printf("Passed testCreateKeyValuePair\n");
// }
//
// void testDestroyKeyValuePair() {
//     printf("Running testDestroyKeyValuePair...\n");
//     KeyValuePair kvp = createKeyValuePair("key", "value", copyString, freeString, printString, copyString, freeString, printString, compareStrings);
//     assert(destroyKeyValuePair(kvp) == success);
//     printf("Passed testDestroyKeyValuePair\n");
// }
//
// void testDisplayKeyValuePair() {
//     printf("Running testDisplayKeyValuePair...\n");
//     KeyValuePair kvp = createKeyValuePair("key", "value", copyString, freeString, printString, copyString, freeString, printString, compareStrings);
//     assert(displayKey(kvp) == success); // Should print "key"
//     printf("\n");
//     assert(displayValue(kvp) == success); // Should print "value"
//     printf("\n");
//     destroyKeyValuePair(kvp);
//     printf("Passed testDisplayKeyValuePair\n");
// }
//
// void testGetFunctions() {
//     printf("Running testGetFunctions...\n");
//     KeyValuePair kvp = createKeyValuePair("key", "value", copyString, freeString, printString, copyString, freeString, printString, compareStrings);
//     assert(strcmp((char *)getKey(kvp), "key") == 0);
//     assert(strcmp((char *)getValue(kvp), "value") == 0);
//     destroyKeyValuePair(kvp);
//     printf("Passed testGetFunctions\n");
// }
//
// void testIsEqualKey() {
//     printf("Running testIsEqualKey...\n");
//     KeyValuePair kvp = createKeyValuePair("key", "value", copyString, freeString, printString, copyString, freeString, printString, compareStrings);
//     assert(isEqualKey(kvp, "key") == true);
//     assert(isEqualKey(kvp, "notKey") == false);
//     destroyKeyValuePair(kvp);
//     printf("Passed testIsEqualKey\n");
// }
//
// int main() {
//     testCreateKeyValuePair();
//     testDestroyKeyValuePair();
//     testDisplayKeyValuePair();
//     testGetFunctions();
//     testIsEqualKey();
//     printf("All tests passed successfully!\n");
//     return 0;
// }
