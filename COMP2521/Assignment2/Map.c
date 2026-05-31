// Implementation of the Map ADT

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Map.h"

struct map { 
    int numCities;     // Number of cities = vertices
    int nR;            // Number of roads = edges
    int **roads;       // Adjacency matrix storing positive road lengths between cities
    char **cityNames;  // id of a city name is the index that contains the city name 
                       // in this array, cityNames[city id][NAME CHAR]
};
// Helper Functions 
static char *myStrdup(char *s);

/**
 * Creates a new map with the given number of cities
 * Assumes that numCities is positive
 */
Map MapNew(int numCities) {
    assert(numCities > 0);

    // malloc space for the whole map
    Map m = malloc(sizeof(*m));
    if (m == NULL) {
        fprintf(stderr, "error: out of memory\n");
        exit(EXIT_FAILURE);
    }
    // initialising the cities (vertices) and roads (edges)
    m->numCities = numCities;
    m->nR = 0;

    // mallocing the roads array
    m->roads = malloc(numCities * sizeof(int *));
    if (m->roads == NULL) {
        fprintf(stderr, "error: out of memory\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < numCities; i++) {
        m->roads[i] = calloc(numCities, sizeof(int));
        if (m->roads[i] == NULL) {
            fprintf(stderr, "error: out of memory\n");
            exit(EXIT_FAILURE);
        }
    }
    // mallocing the cityNames array to store all the names of each city
    m->cityNames = malloc(numCities * sizeof(char *));
    if (m->cityNames == NULL) {
        fprintf(stderr, "error: out of memory\n");
        exit(EXIT_FAILURE);
    }
 
    return m;
}

/**
 * Frees all memory associated with the given map
 */
void MapFree(Map m) {
    // loop through the arrays malloced and free each index
    for (int i = 0; i < m->numCities; i++) {
        free(m->roads[i]);
    }
    free(m->roads);
    for (int i = 0; i < m->numCities; i++) {
        free(m->cityNames[i]);
    }
    free(m->cityNames);
    free(m);
}

/**
 * Returns the number of cities on the given map
 */
int MapNumCities(Map m) {
    return m->numCities;
}

/**
 * Returns the number of roads on the given map
 */
int MapNumRoads(Map m) {
    return m->nR;
}

/**
 * Inserts a road between two cities with the given length
 * Does nothing if there is already a road between the two cities
 * Assumes that the cities are valid and are not the same
 * Assumes that the length of the road is positive
 */
void MapInsertRoad(Map m, int city1, int city2, int length) {
    // if there is no road between the 2 cities
    if (m->roads[city1][city2] == 0) {
        // set the length between the 2 cities which is the length of the road
        m->roads[city1][city2] = length;
        m->roads[city2][city1] = length;
        m->nR++;
    } 
}

/**
 * Sets the name of the given city
 */
void MapSetName(Map m, int city, char *name) {
    m->cityNames[city] = myStrdup(name);
}

/**
 * Returns the name of the given city
 */
char *MapGetName(Map m, int city) {
    return m->cityNames[city];
}

/**
 * Checks if there is a road between the two given cities
 * Returns the length of the road if there is a road, and 0 otherwise
 */
int MapContainsRoad(Map m, int city1, int city2) {
    // check if there is a road between the 2 cities
    if (m->roads[city1][city2] != 0) {
        // if have road, returns the length of the road
        return m->roads[city1][city2];
    }
    // if no road, return 0
    return 0;
}

/**
 * Returns the number of roads connected to the given city and stores
 * them in the given roads array. The `from` field should be equal to
 * `city` for all the roads in the array.
 * Assumes that the roads array is large enough to store all the roads
 */
int MapGetRoadsFrom(Map m, int city, Road roads[]) {
    int i = 0;
    int j = 0;
    // looping thru all the pairs the city has with other cities
    // finding the number of roads this city leads to others
    // if the city index != i because we do not
    // want to compare 0 and 0 for example
    // if (city != i) {
    while (i < m->numCities) {
        if (m->roads[city][i] != 0) {
            roads[j].from = city;
            roads[j].to = i;
            roads[j].length = m->roads[city][i];
            // index in the roads array
            j++;
        }
        // num of roads
        i++; 
    }  
    return j;
}

/**
 * Displays the map
 * !!! DO NOT EDIT THIS FUNCTION !!!
 * This function will work once the other functions are working
 */
void MapShow(Map m) {
    printf("Number of cities: %d\n", MapNumCities(m));
    printf("Number of roads: %d\n", MapNumRoads(m));
    
    Road *roads = malloc(MapNumRoads(m) * sizeof(Road));
    if (roads == NULL) {
        fprintf(stderr, "error: out of memory\n");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < MapNumCities(m); i++) {
        printf("[%d] %s has roads to:", i, MapGetName(m, i));
        int numRoads = MapGetRoadsFrom(m, i, roads);
        for (int j = 0; j < numRoads; j++) {
            if (j > 0) {
                printf(",");
            }
            printf(" [%d] %s (%d)", roads[j].to, MapGetName(m, roads[j].to),
                   roads[j].length);
        }
        printf("\n");
    }
    free(roads);
}

////////////////////////////////////////////////////////////
// Helper Functions

// function to convert the char passed in into a string 
// used in MapSetName function
static char *myStrdup(char *s) {
    char *copy = malloc((strlen(s) + 1) * sizeof(char));
    if (copy == NULL) {
        fprintf(stderr, "Insufficient memory!\n");
        exit(EXIT_FAILURE);
    }
    strcpy(copy,s);
    return copy;
}
