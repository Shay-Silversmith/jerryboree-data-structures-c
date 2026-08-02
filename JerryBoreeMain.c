#include <stdio.h>
#include <math.h>
#include "LinkedList.h"
#include "HashTable.h"
#include "MultiValueHashTable.h"
#include "Jerry.h"
#include "Defs.h"

#define MAX_LINE_LENGTH 300

/** Declarition functions **/

// Function to destroy all global resources and free allocated memory
void destroyAll();

/** This function acts as a "fake" free for elements in multiple ADTs like
 * `mulValHashTable` and `jerriesList`. It doesn't actually free the element
 * but ensures we don't free a Jerry more than once, avoiding segmentation faults in case
 * it's removed from multiple places like `jerriesHash`. */
status unRealFree(Element elem);

// Function to create a copy of a string element
Element copyStr(Element elem);

// Function to free a string element
status freeStr(Element elem);

// Function to print a string element to the standard output
status printStr(Element elem);

// Function to compare two string elements for equality
bool equalStr(Element elem, Element other);

// Function to convert a string element to an integer
int strToInt(Element elem);

// Function to create a Planet object from parameters read from a file
status createPlanetFromFile(const char* name, double x, double y, double z);

// Function to create a Jerry object from parameters read from a file
Jerry *createJerryFromFile(char *id, const char *dimension, char *planetName, int happiness);

// Function to add a physical characteristic to a specific Jerry object using file parameters
status addCharaToJerryFromFile(const char *charaName, double charaValue, Jerry *currJerry);

// Function to calculate the total number of Jerries described in a given Configuration file
int findNumJerries(char *fileName);

// Helper function to determine if a number is a prime number
bool isPrime(int num);

// Function to find the nearest prime number greater than or equal to the input
int findClosestPrimeNum(int num);

// Function to retrieve a specific physical characteristic of a Jerry by name
PhysicalCharacteristic *getPhysicalCharacteristic(Jerry *jerry, char *characteristicName);

// Function to load a configuration file, initializing planets, Jerries, and their characteristics
status loadConfigurationFile(char *fileName);

// Helper function to delete a Jerry and its data from the daycare
status deleteJerryFromDayCare(Jerry *currJerry);

// Function to print the main menu options for interacting with the Jerry daycare system
void printMenu(void);

// Function to add a new Jerry to the daycare
status addNewJerryToDayCare(void);

// Function to add a physical characteristic to an existing Jerry
status addPhysCharaToJerry(void);

// Function to remove a specific physical characteristic from a Jerry
status removePhysCharaFromJerry(void);

// Function to remove a Jerry from the daycare system
status removeJerryFromDayCare(void);

// Function to find the Jerry most similar to a given characteristic value
status findSimilarJerry(void);

// Function to remove the saddest Jerry from the daycare
status removeSaddestJerry(void);

// Function to display information about Jerries, physical characteristics, or planets
status showMeWhatYouGot(void);

// Function to let Jerries participate in an activity, adjusting their happiness levels
status LetTheJerriesPlay(void);

int numOfPlanets;
list planetsList = NULL; // a linked list of planets as elements
list jerriesList = NULL; // a linkedList of jerries as elements
hashTable jerriesHash = NULL; // hashTable that holds pairs of jerries as values and their id's as keys
mulValHashTable physCharaMulHash = NULL;
// multiValueHashTable that holds physical characteristics as keys, list of jerries with that physical characteristic
bool finishRun = false;

void destroyAll() {
    destroyList(planetsList);
    destroyList(jerriesList);
    destroyMultiValueHashTable(physCharaMulHash);
    destroyHashTable(jerriesHash);
}

status unRealFree(Element elem) {
    return success;
}

Element copyStr(Element elem) {
    if (!elem) return NULL;
    char *curStr = (char *) elem;
    char *copyStr = (char *) malloc(strlen(curStr) + 1);
    if (!copyStr)
        destroyAll();
    strcpy(copyStr, curStr);
    return copyStr;
}

status freeStr(Element elem) {
    if (!elem) return failure;
    free((char *) elem);
    return success;
}

status printStr(Element elem) {
    if (!elem) return failure;
    printf("%s : \n", (char *) elem);
    return success;
}

bool equalStr(Element elem, Element other) {
    if (elem == NULL || other == NULL)
        return false;
    if (strcmp((char *) elem, (char *) other) == 0)
        return true;
    return false;
}

int strToInt(Element elem) {
    if (!elem) return 0;
    char *str = (char *) elem;
    int sum = 0;
    for (int i = 0; i < strlen(str); i++)
        sum += (int) str[i];
    return sum;
}

status createPlanetFromFile(const char* name, double x, double y, double z) {
    if (!name || !x || !y || !z) return failure;
    // Create a new Planet object from the provided details
    Planet *planet = createPlanet(name, x, y, z);

    // Check if the planet creation failed
    if (planet == NULL) {
        destroyAll(); // Clean up resources in case of failure
        return failure; // Return failure if planet creation fails
    }

    // Try to append the newly created planet to the planet list
    if (appendNode(planetsList, planet) != success) {
        destroyAll(); // Clean up resources if appending to the list failed
        return failure; // Return failure if appending the planet to the list fails
    }

    return success; // Return success if both creation and appending succeeded
}

Jerry *createJerryFromFile(char *id, const char *dimension, char *planetName, int happiness) {
    // Find the planet by its name in the list
    Planet *planet = searchByKeyInList(planetsList, planetName);
    if (planet == NULL) {
        printf("Error: Planet %s not found.\n", planetName); // Print error if planet is not found
        return NULL; // Return NULL if planet is not found
    }

    // Create the Jerry with the provided parameters
    Jerry *jerry = createJerry(id, planet, dimension, happiness);
    if (jerry == NULL) {
        // Check if Jerry creation failed
        printf("Error: Failed to create Jerry with ID %s.\n", id);
        return NULL; // Return NULL if Jerry creation failed
    }

    // Append the Jerry to the Jerries list
    if (appendNode(jerriesList, jerry) != success) {
        printf("Error: Failed to append Jerry to the list.\n");
        destroyAll(); // Clean up resources in case of failure
        return NULL; // Return NULL if appending to the list failed
    }

    // Add the Jerry to the hash table
    if (addToHashTable(jerriesHash, jerry->id, jerry) != success) {
        printf("Error: Failed to add Jerry to the hash table.\n");
        destroyAll(); // Clean up resources in case of failure
        return NULL; // Return NULL if adding to the hash table failed
    }
    return jerry; // Return the newly created Jerry if everything succeeded
}

status addCharaToJerryFromFile(const char *charaName, double charaValue, Jerry *currJerry) {
    // Check if the character name or value is NULL
    if (charaName == NULL) {
        return failure; // Return failure if either is NULL
    }

    // Create a new PhysicalCharacteristic object with the given name and value
    PhysicalCharacteristic *charaToAdd = createPhysicalCharacteristic(charaName, charaValue);

    // Add the physical characteristic to the current Jerry
    if (addPhysicalCharacteristic(currJerry, charaToAdd) == failure) {
        destroyAll(); // Clean up resources in case of failure
        return failure; // Return failure if adding to Jerry failed
    }

    // Add the physical characteristic to a multi-value hash table for tracking
    if (addToMultiValueHashTable(physCharaMulHash, charaToAdd->name, currJerry) == failure) {
        destroyAll(); // Clean up resources in case of failure
        return failure; // Return failure if adding to hash table failed
    }

    // Return success if everything succeeded
    return success;
}

int findNumJerries(char *fileName) {
    int counter = 0; // number of jerries and planets
    FILE *file = fopen(fileName, "r");
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        if (line[0] != '\t')
            counter++;
    }
    fclose(file);
    return counter - numOfPlanets - 2 ; // 2 is for "jerries" and "planets" lines
}

// Helper function to check if a number is prime
bool isPrime(int num) {
    if (num <= 1) return false; // Numbers less than or equal to 1 are not prime
    if (num <= 3) return true; // 2 and 3 are prime numbers
    if (num % 2 == 0 || num % 3 == 0) return false; // Eliminate multiples of 2 and 3

    // Check divisors up to the square root of the number
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

// Function to find the nearest prime number greater than or equal to the input
int findClosestPrimeNum(int num) {
    // Start from the given number and check each successive number
    while (!isPrime(num)) {
        num++;
    }
    return num; // Return the first prime found
}

PhysicalCharacteristic *getPhysicalCharacteristic(Jerry *jerry, char *characteristicName) {
    if (jerry == NULL || characteristicName == NULL) {
        return NULL; // Handle invalid input
    }

    // Iterate through the Jerry's characteristics to find the matching one
    for (int i = 0; i < jerry->numCharacteristics; i++) {
        if (strcmp(jerry->characteristics[i]->name, characteristicName) == 0) {
            return jerry->characteristics[i]; // Return the matching characteristic
        }
    }

    return NULL; // If no matching characteristic is found
}

status loadConfigurationFile(char *fileName) {
    // Attempt to open the configuration file for reading
    FILE *file = fopen(fileName, "r");
    if (!file) {
        printf("Unable to open the configuration file.\n");
        return failure; // Return failure if the file cannot be opened
    }

    // Variables for processing the file
    char line[MAX_LINE_LENGTH]; // Buffer for reading lines from the file
    Jerry *currJerry = NULL;
    int numOfJerries = findNumJerries(fileName);

    // Read Planets
    fgets(line, MAX_LINE_LENGTH, file); // Skip "Planets"
    for (int i = 0; i < numOfPlanets; i++) {
        fgets(line, MAX_LINE_LENGTH, file);
        char name[MAX_LINE_LENGTH];
        double x, y, z;
        sscanf(line, "%[^,],%lf,%lf,%lf", name, &x, &y, &z);
        if (createPlanetFromFile(name, x, y, z) == failure) {
            printf("Error: Failed to create planet %s.\n", name);
            return failure; // Fail if planet creation fails
        }
    }

    // Reading the "Jerries" section
    fgets(line, MAX_LINE_LENGTH, file); // Skip "Jerries"
    fgets(line, MAX_LINE_LENGTH, file); // Read and get the first Jerry
    for (int i = 0; i < numOfJerries; i++) {
        // Parse Jerry
        char id[MAX_LINE_LENGTH], dimension[MAX_LINE_LENGTH], planetName[MAX_LINE_LENGTH];
        int happinessLevel;
        sscanf(line, "%[^,],%[^,],%[^,],%d", id, dimension, planetName, &happinessLevel);
        currJerry = createJerryFromFile(id, dimension, planetName, happinessLevel);
        if (!currJerry) {
            printf("Error: Failed to create Jerry.\n");
            return failure; // Fail if Jerry creation fails
        }
        // Parse physical characteristics
        while (fgets(line, MAX_LINE_LENGTH, file)) {
            // Stop when an empty line or a line without ':' (indicating no more characteristics)
            if (line[0] == '\n' || line[0] == '\r' || !strchr(line, ':')) {
                break;
            }
            // Parse the characteristic
            char characteristicName[MAX_LINE_LENGTH];
            double value;
            if (sscanf(line, "\t%[^:]:%lf", characteristicName, &value) == 2) {
                addCharaToJerryFromFile(characteristicName, value, currJerry);
            }
        }
    }
    // Close the file after processing
    fclose(file);
    return success; // Return success if everything processed correctly
}

// helper function to delete a Jerry from the daycare system
status deleteJerryFromDayCare(Jerry *currJerry) {
    // Loop through all the characteristics of the current Jerry
    for (int i = 0; i < currJerry->numCharacteristics; i++) {
        // Try to remove each characteristic from the multi-value hash table
        if (removeFromMultiValueHashTable(physCharaMulHash, currJerry->characteristics[i]->name, currJerry) !=
            success)
            return MemoryFailure; // same behavior as previous functions
    }

    // Attempt to delete the Jerry from the list of Jerries
    if (deleteNode(jerriesList, currJerry) != success)
        return MemoryFailure;

    // Attempt to remove the Jerry from the main hash table
    if (removeFromHashTable(jerriesHash, currJerry->id) != success)
        return MemoryFailure;

    printf("Rick thank you for using our daycare service ! Your Jerry awaits ! \n");
    return success;
}

void printMenu() {
    printf("Welcome Rick, what are your Jerry's needs today ? \n");
    printf("1 : Take this Jerry away from me \n");
    printf("2 : I think I remember something about my Jerry \n");
    printf("3 : Oh wait. That can't be right \n");
    printf("4 : I guess I will take back my Jerry now \n");
    printf("5 : I can't find my Jerry. Just give me a similar one \n");
    printf("6 : I lost a bet. Give me your saddest Jerry \n");
    printf("7 : Show me what you got \n");
    printf("8 : Let the Jerries play \n");
    printf("9 : I had enough. Close this place \n");
}

status addNewJerryToDayCare() {
    char jerryId[300]; // Buffer to hold the Jerry's ID
    char planetName[300]; // Buffer to hold the name of the planet
    char dimension[300]; // Buffer to hold the dimension of the Jerry
    int happinessLevel; // Variable to hold the happiness level of the Jerry

    printf("What is your Jerry's ID ? \n");
    scanf("%s", jerryId);

    // Check if the Jerry is already in the system by looking up the ID in the hash table
    Element jID = lookupInHashTable(jerriesHash, jerryId);
    if (jID != NULL) // If the ID is already in the system, prevent duplication
    {
        printf("Rick did you forgot ? you already left him here ! \n");
        return failure; // Return failure if the Jerry is already in the system
    }

    // Ask the user for the planet of the Jerry
    printf("What planet is your Jerry from ? \n");
    scanf("%s", planetName);
    Element planet = searchByKeyInList(planetsList, planetName);
    if (planet == NULL) // If the planet does not exist in the system, return failure
    {
        printf("%s is not a known planet ! \n", planetName);
        return failure;
    }

    // Ask the user for the Jerry's dimension
    printf("What is your Jerry's dimension ? \n");
    scanf("%s", dimension);

    // Ask the user for the happiness level of the Jerry
    printf("How happy is your Jerry now ? \n");
    scanf("%d", &happinessLevel);

    // Create the Jerry object using the provided information
    Jerry *jerry = createJerry(jerryId, (Planet *) planet, dimension, happinessLevel);
    if (!jerry) // If there is an error in creating the Jerry, return failure
        return MemoryFailure;

    // Add the Jerry to the daycare's list of Jerries
    if (appendNode(jerriesList, jerry) != success) {
        return MemoryFailure; // If adding the Jerry to the list fails, return failure
    }

    // Add the Jerry to the hash table for quick lookup
    if (addToHashTable(jerriesHash, jerryId, jerry) != success)
        return MemoryFailure; // If adding the Jerry to the hash table fails, return failure

    printJerry(jerry);
    return success;
}

status addPhysCharaToJerry() {
    char jerryId[300]; // Buffer to hold the Jerry's ID
    char inputPhysChara[300]; // Buffer to hold the name of the physical characteristic
    float value; // Variable to hold the value of the physical characteristic

    // Ask the user for the Jerry's ID
    printf("What is your Jerry's ID ? \n");
    scanf("%s", jerryId);

    // Check if the Jerry exists in the system by looking up the ID in the hash table
    Jerry *jerry = (Jerry *) lookupInHashTable(jerriesHash, jerryId);
    if (jerry == NULL) // If the Jerry is not found in the system, return failure
    {
        printf("Rick this Jerry is not in the daycare ! \n");
        return failure;
    }

    // Ask the user for the physical characteristic to add to the Jerry
    printf("What physical characteristic can you add to Jerry - %s ? \n", jerryId);
    scanf("%s", inputPhysChara);

    // Check if the Jerry already has this physical characteristic
    if (hasPhysicalCharacteristic(jerry, inputPhysChara) == true) // If the characteristic is already present
    {
        printf("The information about his %s already available to the daycare ! \n", inputPhysChara);
        return failure; // Return failure if the characteristic is already present
    }

    // Ask the user for the value of the physical characteristic
    printf("What is the value of his %s ? \n", inputPhysChara);
    scanf("%f", &value);

    // Create a new physical characteristic object
    PhysicalCharacteristic *physCharaToAdd = createPhysicalCharacteristic(inputPhysChara, value);
    if (physCharaToAdd == NULL) // If creation of the characteristic fails, return failure
        return MemoryFailure;

    // Add the physical characteristic to the Jerry
    if (addPhysicalCharacteristic(jerry, physCharaToAdd) != success) // If adding to Jerry fails
        return MemoryFailure;

    // Add the Jerry to the multi-value hash table for the new physical characteristic
    if (addToMultiValueHashTable(physCharaMulHash, inputPhysChara, jerry) != success)
        // If adding to the hash table fails
        return MemoryFailure;

    // Display the elements in the multi-value hash table for the newly added characteristic
    displayMultiValueHashElementsByKey(physCharaMulHash, inputPhysChara);

    return success;
}

status removePhysCharaFromJerry() {
    char jerryId[300];
    char inputPhysChara[300];
    printf("What is your Jerry's ID ? \n");
    scanf("%s", jerryId);

    // Check if Jerry is in the system
    Jerry *jerry = (Jerry *) lookupInHashTable(jerriesHash, jerryId);
    if (jerry == NULL) // ID is not in the system
    {
        printf("Rick this Jerry is not in the daycare ! \n");
        return failure;
    }
    printf("What physical characteristic do you want to remove from Jerry - %s ? \n", jerryId);
    scanf("%s", inputPhysChara);
    if (hasPhysicalCharacteristic(jerry, inputPhysChara) == false) // Jerry doesn't have this characteristic
    {
        printf("The information about his %s not available to the daycare ! \n", inputPhysChara);
        return failure;
    }

    /// removing characteristic from jerry and the jerry from characteristics hashTable
    if (removeFromMultiValueHashTable(physCharaMulHash, inputPhysChara, jerry) != success)
        return MemoryFailure; // same behavior as last function

    if (removePhysicalCharacteristic(jerry, inputPhysChara) != success)
        return MemoryFailure;

    printJerry(jerry);
    return success;
}

status removeJerryFromDayCare() {
    char jerryId[300];
    printf("What is your Jerry's ID ? \n");
    scanf("%s", jerryId);

    // Check if Jerry is in the system
    Jerry *jerry = (Jerry *) lookupInHashTable(jerriesHash, jerryId);
    if (jerry == NULL) // ID is not in the system
    {
        printf("Rick this Jerry is not in the daycare ! \n");
        return failure;
    }
    return deleteJerryFromDayCare(jerry);
}

status findSimilarJerry() {
    char inputPhysChara[300];
    float rememberedValue;

    // Prompt Rick to specify the physical characteristic he remembers
    printf("What do you remember about your Jerry ? \n");
    scanf("%s", inputPhysChara);

    // Lookup Jerries with the specified physical characteristic in the multi valute hash table
    list jerriesWithPhysChara = lookupInMultiValueHashTable(physCharaMulHash, inputPhysChara);
    if (jerriesWithPhysChara == NULL || getLengthList(jerriesWithPhysChara) == 0)
    // No jerry in the daycare has this characteristics
    {
        printf("Rick we can not help you - we do not know any Jerry's %s ! \n", inputPhysChara);
        return failure;
    }

    // Prompt Rick to provide the value of the remembered characteristic
    printf("What do you remember about the value of his %s ? \n", inputPhysChara);
    scanf("%f", &rememberedValue);

    Jerry *closestJerry = NULL; // Initalize a pointer to store the most similar Jerry
    float minDiff = INFINITY; // Minimum difference initialized to infinity

    // Iterate through the list of Jerries with the specified characteristic
    for (int i = 1; i <= getLengthList(jerriesWithPhysChara); i++) {
        Jerry *currentJerry = (Jerry *) getDataByIndex(jerriesWithPhysChara, i);

        // Retrieve the specified physical characteristic from the current Jerry
        PhysicalCharacteristic *physChar = getPhysicalCharacteristic(currentJerry, inputPhysChara);
        if (physChar == NULL) {
            continue; // Skip this Jerry if the characteristic is not present
        }

        // Calculate the absolute difference between the remembered value and the Jerry's value
        float diff = fabs(physChar->value - rememberedValue);
        if (diff < minDiff) {
            // Update the closest Jerry if a smaller difference is found
            minDiff = diff;
            closestJerry = currentJerry;
        }
    }

    printf("Rick this is the most suitable Jerry we found : \n");
    printJerry(closestJerry);
    return deleteJerryFromDayCare(closestJerry);
}

status removeSaddestJerry() {
    int numOfJerries = getLengthList(jerriesList); // Get the total number of Jerries in the daycare
    if (numOfJerries == 0) {
        // If no Jerries are in the daycare, return failure
        printf("Rick we can not help you - we currently have no Jerries in the daycare ! \n");
        return failure;
    }

    int minHappinessLevel = 101;
    // Set initial happiness level higher than the max possible (assuming max happiness is 100)
    Jerry *saddestJerry = (Jerry *)getDataByIndex(jerriesList, 0); // Variable to store the saddest Jerry

    // Loop through all Jerries in the daycare to find the one with the lowest happiness level
    for (int i = 1; i < numOfJerries + 1 ; i++) {
        Jerry *currJerry = (Jerry *) getDataByIndex(jerriesList, i); // Get the current Jerry from the list
        if (currJerry->happinessLevel < minHappinessLevel) // If the current Jerry is sadder than the previous one
        {
            minHappinessLevel = currJerry->happinessLevel; // Update the minimum happiness level
            saddestJerry = currJerry; // Update the saddest Jerry pointer
        }
    }

    // Print the details of the saddest Jerry
    printf("Rick this is the most suitable Jerry we found : \n");
    printJerry(saddestJerry);

    // Remove the saddest Jerry from the daycare and return the result of the deletion
    return deleteJerryFromDayCare(saddestJerry);
}


status showMeWhatYouGot() {
    char input[300];
    printf("What information do you want to know ? \n");
    printf("1 : All Jerries \n");
    printf("2 : All Jerries by physical characteristics \n");
    printf("3 : All known planets \n");
    scanf("%s", input);

    if (strlen(input) > 1) {
        printf("Rick this option is not known to the daycare ! \n");
        return failure;
    }
    int choice = atoi(input);
    switch (choice) {
        case 1: // All Jerries
            if (getLengthList(jerriesList) == 0) {
                printf("Rick we can not help you - we currently have no Jerries in the daycare ! \n");
                return failure;
            }
            displayList(jerriesList);
            return success;

        case 2: // All Jerries by physical characteristics
            printf("What physical characteristics ? \n");
            char inputPhysChara[300];
            scanf("%s", inputPhysChara);
            if (displayMultiValueHashElementsByKey(physCharaMulHash, inputPhysChara) != success) {
                printf("Rick we can not help you - we do not know any Jerry's %s ! \n", inputPhysChara);
                return failure;
            }
            return success;

        case 3: // All known planets
            displayList(planetsList);
            return success;

        default: // input is not 1-3
        {
            printf("Rick this option is not known to the daycare ! \n");
            return failure;
        }
    }
}

status LetTheJerriesPlay() {
    char input[300]; // To store the user's input for the activity choice
    printf("What activity do you want the Jerries to partake in ? \n");
    printf("1 : Interact with fake Beth \n");
    printf("2 : Play golf \n");
    printf("3 : Adjust the picture settings on the TV \n");
    scanf("%s", input);

    // Validate that the input is a single character representing the choice
    if (strlen(input) > 1) {
        printf("Rick this option is not known to the daycare ! \n");
        return failure; // If input is invalid, return failure
    }
    int choice = atoi(input); // Convert the input string to an integer for activity selection
    Jerry *currJerry; // Variable to hold the current Jerry

    switch (choice) {
        case 1: // Interact with fake Beth

            // Adjust happiness levels based on the interaction with fake Beth
            for (int i = 1; i <= getLengthList(jerriesList); i++) {
                currJerry = (Jerry *) getDataByIndex(jerriesList, i);
                if (currJerry->happinessLevel >= 20)
                    currJerry->happinessLevel += 15; // Increase happiness if Jerry is happier than 20
                else
                    currJerry->happinessLevel -= 5; // Decrease happiness if Jerry is less happ
            }
            break;

        case 2: // Play golf

            // Adjust happiness levels based on playing golf
            for (int i = 1; i <= getLengthList(jerriesList); i++) {
                currJerry = (Jerry *) getDataByIndex(jerriesList, i);
                if (currJerry->happinessLevel >= 50)
                    currJerry->happinessLevel += 10; // Increase happiness if Jerry is happier than 50
                else
                    currJerry->happinessLevel -= 10; // Decrease happiness if Jerry is less happy
            }
            break;

        case 3: // Adjust the picture settings on the TV

            // Increase happiness for all Jerries by a fixed amount
            for (int i = 1; i <= getLengthList(jerriesList); i++) {
                currJerry = (Jerry *) getDataByIndex(jerriesList, i);
                currJerry->happinessLevel += 20; // Increase happiness for all Jerries
            }
            break;

        default:
            // If an invalid option is chosen, print an error message and return failure
            printf("Rick this option is not known to the daycare ! \n");
            return failure;
    }

    // Ensure happiness levels are within the valid range (0-100)
    for (int i = 1; i <= getLengthList(jerriesList); i++) // check jerries happiness level are in range (0-100)
    {
        currJerry = (Jerry *) getDataByIndex(jerriesList, i);
        if (currJerry->happinessLevel > 100)
            currJerry->happinessLevel = 100; // Cap happiness at 100
        if (currJerry->happinessLevel < 0)
            currJerry->happinessLevel = 0; // Ensure happiness is not negative
    }

    // Print message indicating the end of the activity and display the updated list of Jerries
    printf("The activity is now over ! \n");
    displayList(jerriesList); // Display the updated list of Jerries
    return success;
}


int main(int argc, char *argv[]) {
    // Check if the correct number of arguments is provided (program name, number of planets, and configuration file)
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <numOfPlanets> <configurationFile>\n", argv[0]);
        exit(1); // Exit if arguments are incorrect
    }

    numOfPlanets = atoi(argv[1]); // Convert the number of planets from string to integer
    char* configurationFile = argv[2]; // Get the configuration file name from arguments

    // Check if the configuration file is valid
    if (configurationFile == NULL) {
        printf("File Problem \n");
        destroyAll(); // Cleanup resources if there's a file problem
    }

    // Get the number of Jerries from the configuration file
    int numOfJerries = findNumJerries(configurationFile);

    /** Calculate the size of the hash table as the smallest prime number
    * greater than or equal to twice the number of Jerries in the system.
    This ensures a good distribution of elements in the hash table */
    int hashSize = findClosestPrimeNum(numOfJerries * 2);

    /** Calculate the size of the multi-value hash table as the smallest prime number
    * greater than or equal to three times the number of Jerries in the system.
    This ensures a good distribution of values across the hash table, reducing collisions */
    int mulHashSize = findClosestPrimeNum(numOfJerries * 3);

    // Initialize the various data structures (linked lists, hash tables, multi value hash table.)
    planetsList = createLinkedList(copyPlanet, destroyPlanet, printPlanet, equalPlanet);
    jerriesList = createLinkedList(copyJerry, unRealFree, printJerry, equalJerry);
    jerriesHash = createHashTable(copyStr, freeStr, printStr, copyJerry, destroyJerry, printJerry, equalStr,
                                  strToInt, hashSize);
    physCharaMulHash = createMultiValueHashTable(copyStr, freeStr, printStr, copyJerry, unRealFree, printJerry,
                                                 equalStr, equalJerry, strToInt, mulHashSize);

    // Check if the creation of data structures failed
    if (!planetsList || !jerriesList || !jerriesHash || !physCharaMulHash)
        destroyAll(); // Cleanup resources if there was an error

    char input[300]; // Variable to store user input
    int choice = 0;

    // Load the configuration file into the system
    loadConfigurationFile(configurationFile);

    do {
        // Print the menu and get user input for the next action
        printMenu();
        scanf("%s", input); // Inserting user input (choice) into input

        if (strlen(input) != 1) // The input must be between (1-9)
        {
            printf("Rick this option is not known to the daycare ! \n");
            continue; // If the input is invalid, prompt the user again
        }
        int choice = atoi(input);

        if (choice < 1) {
            printf("Rick this option is not known to the daycare ! \n");
            continue; // If the input is invalid, prompt the user again
        }

        switch (choice) {
            case 1: // Take this Jerry away from me
                if (addNewJerryToDayCare() == MemoryFailure) {
                    printf("A memory problem has been detected in the program \n");
                    destroyAll();
                }
                break;

            case 2: // I think I remember something about my Jerry

                if (addPhysCharaToJerry() == MemoryFailure) {
                    printf("A memory problem has been detected in the program \n");
                    destroyAll();
                }
                break;

            case 3: // Oh wait. That can't be right

                if (removePhysCharaFromJerry() == MemoryFailure) {
                    printf("A memory problem has been detected in the program \n");
                    destroyAll();
                }
                break;

            case 4: // I guess I will take back my Jerry now

                if (removeJerryFromDayCare() == MemoryFailure) {
                    printf("A memory problem has been detected in the program \n");
                    destroyAll();
                }
                break;

            case 5: // I can't find my Jerry. Just give me a similar one

                if (findSimilarJerry() == MemoryFailure) {
                    printf("A memory problem has been detected in the program \n");
                    destroyAll();
                }
                break;

            case 6: // I lost a bet. Give me your saddest Jerry
                if (removeSaddestJerry() == MemoryFailure) {
                    printf("A memory problem has been detected in the program n");
                    destroyAll();
                }
                break;

            case 7:
                showMeWhatYouGot();
                break;

            case 8: // Let the Jerries play
                if (getLengthList(jerriesList) == 0)
                    printf("Rick we can not help you - we currently have no Jerries in the daycare ! \n");
                else
                    LetTheJerriesPlay();
                break;

            case 9: // I had enough. Close this place
                destroyAll();
                printf("The daycare is now clean and close ! \n");
                exit(0);

            default:

                break;
        }
    } while (choice != 9); // Continue the loop until the user chooses to exit (choice 9)
}
