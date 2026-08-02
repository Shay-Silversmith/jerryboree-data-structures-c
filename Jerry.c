#include "Jerry.h"
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

// function that create Planet
Planet* createPlanet(const char* name, double x, double y, double z) {
    if (!name) return NULL;

    // Allocate memory for the planet
    Planet* planet = (Planet*)malloc(sizeof(Planet));
    if (!planet) {
        printf("Memory Problem\n");
        return NULL;
    }

    planet->name = (char*)malloc(strlen(name) + 1);
    if (!planet->name) {
        free(planet);
        printf("Memory Problem\n");
        return NULL;
    }
    strcpy(planet->name, name); // Copy the name into the planet object

    planet->x = x;
    planet->y = y;
    planet->z = z;
    return planet;

}

// function that create Physical Characteristic
PhysicalCharacteristic* createPhysicalCharacteristic(const char* name, double value) {
    if (!name) return NULL;

    // Allocate memory for the PhysicalCharacteristic
    PhysicalCharacteristic* characteristics = (PhysicalCharacteristic*)malloc(sizeof(PhysicalCharacteristic));
    if (!characteristics) {
        printf("Memory Problem\n");
        return NULL;
    }

    characteristics->name = (char*)malloc(strlen(name) + 1);
    if (!characteristics->name) {
        free(characteristics);
        printf("Memory Problem\n");
        return NULL;
    }
    strcpy(characteristics->name, name);
    characteristics->value = value;
    return characteristics;
}

// function that create new Origin
Origin* createOrigin(Planet* planet, const char* dimension) {
    if (!planet || !dimension) return NULL;

    Origin* origin = (Origin*)malloc(sizeof(Origin));
    if (!origin) {
        printf("Memory Problem\n");
        return NULL;
    }

    origin->dimension = (char*)malloc(strlen(dimension) + 1);
    if (!origin->dimension) {
        free(origin);
        printf("Memory Problem\n");
        return NULL;
    }

    strcpy(origin->dimension, dimension);
    origin->planet = planet;
    return origin;
}

// function that Create new Jerry
Jerry* createJerry(const char* id, Planet* planet, const char* dimension, int happinessLevel) {
    if (!id || !planet || !dimension) return NULL;

    // Create the Origin object
    Origin* origin = createOrigin(planet, dimension);
    if (!origin) {
        printf("Memory Problem\n");
        return NULL;
    }

    // Allocate and copy Jerry's ID
    Jerry* newJerry = (Jerry*)malloc(sizeof(Jerry));
    if (!newJerry) {
        printf("Memory Problem\n");
        destroyOrigin(origin); // Clean up the origin object if Jerry creation fails
        return NULL;
    }

    // Allocate and copy Jerry's ID
    newJerry->id = (char*)malloc(strlen(id) + 1);
    if (!newJerry->id) {
        printf("Memory Problem\n");
        free(newJerry);
        return NULL;
    }

    strcpy(newJerry->id, id);

    // Initialize Jerry's fields
    newJerry->origin = origin;
    newJerry->happinessLevel = happinessLevel;
    newJerry->characteristics = NULL;
    newJerry->numCharacteristics = 0;
    return newJerry;
}

// Function to check whether a physical trait exists for Jerry
bool hasPhysicalCharacteristic(const Jerry* jerry, const char* characteristicName) {
    if (!jerry || !characteristicName) return false;

    for (int i = 0; i < jerry->numCharacteristics; i++) {
        if (strcmp(jerry->characteristics[i]->name, characteristicName) == 0) {
            return true;
        }
    }
    return false;
}

// function that add a physical characteristics to a Jerry
status addPhysicalCharacteristic(Jerry* jerry, PhysicalCharacteristic* characteristicName) {
    if (!jerry || !characteristicName) return failure;

    // verify that the physical property does not already exist
    if (hasPhysicalCharacteristic(jerry, characteristicName->name)) {
        return failure;
    }

    PhysicalCharacteristic** temp = (PhysicalCharacteristic**)realloc(jerry->characteristics, (jerry->numCharacteristics + 1) * sizeof(PhysicalCharacteristic*));
    if (!temp) {
        printf("Memory Problem\n");
        return failure;
    }

    jerry->characteristics = temp;
    jerry->characteristics[jerry->numCharacteristics] = characteristicName;
    jerry->numCharacteristics++;
    return success;
}

// function that remove physical characteristics if exist
status removePhysicalCharacteristic(Jerry* jerry, const char* characteristicName) {
    if (!jerry || !characteristicName) return failure;

    // Check if the characteristic exists
    if (!hasPhysicalCharacteristic(jerry, characteristicName)) return failure;

    // Find and remove the characteristic
    for (int i = 0; i < jerry->numCharacteristics; i++) {
        if (strcmp(jerry->characteristics[i]->name, characteristicName) == 0) {
            free(jerry->characteristics[i]->name);
            free(jerry->characteristics[i]);

            // Shift remaining characteristics
            for (int j = i; j < jerry->numCharacteristics - 1; j++) {
                jerry->characteristics[j] = jerry->characteristics[j + 1];
            }

            jerry->numCharacteristics--;

            // Resize the array after removing an element
            if (jerry->numCharacteristics > 0) {
                PhysicalCharacteristic** temp = (PhysicalCharacteristic**)realloc(jerry->characteristics, jerry->numCharacteristics * sizeof(PhysicalCharacteristic*));
                if (temp) jerry->characteristics = temp;
                else {
                    printf("Memory Problem\n");
                    return failure;
                }
            } else {
                free(jerry->characteristics);
                jerry->characteristics = NULL;
            }
            return success;
        }
    }
    return failure; // if the Characteristic was not found, return failuer
}

// Function to print Jerry
status printJerry(Element elem) {
    if (!elem) return failure;

    Jerry * jerry = (Jerry *)elem;
    printf("Jerry , ID - %s : \n", jerry->id);
    printf("Happiness level : %d \n", jerry->happinessLevel);
    printf("Origin : %s \n", jerry->origin->dimension);
    printPlanet(jerry->origin->planet);

    // Checks if Jerry has a physical Characteristics
    if (jerry->numCharacteristics > 0) {
        printf("Jerry's physical Characteristics available : \n\t");
        for (int i = 0; i < jerry->numCharacteristics; i++) {
            printf("%s : %.2f ", jerry->characteristics[i]->name, jerry->characteristics[i]->value);
            if (i < jerry->numCharacteristics - 1) {
                printf(", ");
            } else {
                printf("\n");
            }
        }
    }
    return success;
}

// Planet print function
status printPlanet(Element elem) {
    if (!elem) return failure;

    Planet * planet = (Planet *)elem;
    printf("Planet : %s (%.2f,%.2f,%.2f) \n", planet->name, planet->x, planet->y, planet->z);
    return success;
}

// Copy Jerry function
Element copyJerry(Element elem) {
    return elem;
}

// Copy Planet function
Element copyPlanet(Element elem) {
    return elem;
}

bool equalJerry(Element elem, Element other) {
    if(elem == NULL || other == NULL)
        return false;
    Jerry * curJerry = (Jerry *)elem;
    Jerry * otherJerry = (Jerry *)other;
    if(strcmp(curJerry->id, otherJerry->id) == 0)
        return true;
    return false;
}

bool equalPlanet(Element elem, Element other) {
    if(elem == NULL || other == NULL)
        return false;
    Planet * curPlanet = (Planet *)elem;
    char* otherPlanet = (char*)other;
    if(strcmp(curPlanet->name, otherPlanet) == 0)
        return true;
    return false;
}

// Destroy function of Planet
status destroyPlanet(Element elem) {
    if (!elem) return failure;
    Planet * planet = (Planet *)elem;
    free(planet->name);
    free(planet);
    return success;
}

// Destroy function of Origin
status destroyOrigin(Origin *origin) {
    if (!origin) return failure;
    free(origin->dimension);
    free(origin);
    return success;
}

// Destroy function of PhysicalCharacteristic
status destroyPhysicalCharacteristic(Element elem) {
    if (!elem) return failure;
    PhysicalCharacteristic * physChara = (PhysicalCharacteristic *)elem;
    free(physChara->name);
    free(physChara);
    return success;
}

// Destroy function of Jerry
status destroyJerry(Element elem) {
    if (!elem) return failure;
    Jerry * jerry = (Jerry *)elem;
    for (int i = 0; i < jerry->numCharacteristics; i++) {
        destroyPhysicalCharacteristic(jerry->characteristics[i]);
    }
    free(jerry->characteristics);
    destroyOrigin(jerry->origin);
    free(jerry->id);
    free(jerry);
    return success;
}



