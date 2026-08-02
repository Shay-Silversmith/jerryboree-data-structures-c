#ifndef JERRY_H
#define JERRY_H
#include "Defs.h"

// Struct for Planet
typedef struct Planet_t
{
    char* name;
    float x;
    float y;
    float z;
} Planet;

// struct for Origin Creature in space
typedef struct Origin_t {
    Planet* planet;
    char* dimension;

} Origin;

// struct for Physical Characteristic
typedef struct PhysicalCharacteristic_t {
    char* name;
    float value;
} PhysicalCharacteristic;

// struct for Jerry
typedef struct Jerry {
    char* id;
    int happinessLevel;
    Origin* origin;
    PhysicalCharacteristic** characteristics;
    int numCharacteristics; //amount of characteristics
} Jerry;

// Create functions
Planet* createPlanet(const char* name, double x, double y, double z);
PhysicalCharacteristic* createPhysicalCharacteristic(const char* name, double value);
Origin* createOrigin(Planet* planet, const char* dimension);
Jerry* createJerry(const char* id, Planet* planet, const char* dimension, int happinessLevel);

// Check function whether a physical trait exists for Jerry
bool hasPhysicalCharacteristic(const Jerry* jerry, const char* characteristicName);

// Add and remove Physical Characteristic to Jerry
status addPhysicalCharacteristic(Jerry* jerry, PhysicalCharacteristic* characteristicName);
status removePhysicalCharacteristic(Jerry* jerry, const char* characteristicName);

// Print functions
status printJerry(Element);
status printPlanet(Element);

/// Copies function - a shallow copy we don't want duplicates and returns it
Element copyJerry(Element);
Element copyPlanet(Element);

/// This function compares two jerries by their id, if they're equal returns true, otherwise false
bool equalJerry(Element, Element);

/// This function compares two Planets by their name, if they're the same returns true, false otherwise
bool equalPlanet(Element, Element);

// Destroy functions
status destroyPlanet(Element);
status destroyOrigin(Origin *origin);
status destroyPhysicalCharacteristic(Element);
status destroyJerry(Element);

#endif