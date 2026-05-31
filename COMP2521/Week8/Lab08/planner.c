// Algorithms to design electrical grids

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"
#include "Place.h"
#include "PQ.h"

////////////////////////////////////////////////////////////////////////
// Your task
static double citiesDist(Place p1, Place p2);

/**
 * Designs  a minimal cost electrical grid that will deliver electricity
 * from a power plant to all the given cities. Power lines must be built
 * between cities or between a city and a power plant.  Cost is directly
 * proportional to the total length of power lines used.
 * Assumes  that  numCities  is at least 1 (numCities is the size of the
 * cities array).
 * Stores the power lines that need to be built in the given  powerLines
 * array, and returns the number of power lines stored. Assumes that the
 * powerLines array is large enough to store all required power lines.
 */
int planGrid1(Place cities[], int numCities, Place powerPlant,
              PowerLine powerLines[]) {
    // TODO: Complete this function

    // total cities + powerplant
    // acts as total number of vertices
    int totalPlaces = numCities + 1;
    Graph g = GraphNew(totalPlaces);
    int powerPlantIndex = numCities;

    // filling up graph g with alot of edges linking to each and every 
    // city and powerplant.
    // looping through all the cities 
    for (int i = 0; i < numCities; i++) {
        // finding the dist between each city and powerPlant
        double distance = citiesDist(cities[i], powerPlant);
        // inserting an edge between that city and powerPlant
        GraphInsertEdge(g, (Edge){i, powerPlantIndex, distance});
        // looping thru again to form another network of edges
        // between each city by calculating their dist first
        for (int j = i + 1; j < numCities; j++) {
            distance = citiesDist(cities[i], cities[j]); 
            GraphInsertEdge(g, (Edge){i, j, distance});
        }

    }
    // Form a MST using the complicated (complete) graph we have now
    // to determine the optimal configuration of powerlines
    Graph MST = GraphMST(g);

    // counter to keep track of number of powerline used in this implementation
    int n = 0;
    for (int i = 0; i < numCities; i++) {
        // between a city and powerPlant
        if (GraphIsAdjacent(MST, i, powerPlantIndex)) {
            powerLines[n++] = (PowerLine){cities[i], powerPlant};
        }
        for (int j = i + 1; j < numCities; j++) {
            // between two cities
            if (GraphIsAdjacent(MST, i, j)) {
                powerLines[n++] = (PowerLine){cities[i], cities[j]};
            }
        }

    }
    GraphFree(g);
    GraphFree(MST);

    return n;
}


// calculates the distance between two places
// takes in two places and returns the distance(double)
static double citiesDist(Place p1, Place p2) {
    int x1 = p1.x;
    int x2 = p2.x;
    int y1 = p1.y;
    int y2 = p2.y;
    double distance = sqrt(pow((x1 - x2), 2) + pow((y1 - y2), 2));

    return distance;
}
////////////////////////////////////////////////////////////////////////
// Optional task

/**
 * Designs  a minimal cost electrical grid that will deliver electricity
 * to all the given cities.  Power lines must be built between cities or
 * between a city and a power plant.  Cost is directly  proportional  to
 * the  total  length of power lines used.  Assume that each power plant
 * generates enough electricity to supply all cities, so not  all  power
 * plants need to be used.
 * Assumes  that  numCities and numPowerPlants are at least 1 (numCities
 * and numPowerPlants are the sizes of the cities and powerPlants arrays
 * respectively).
 * Stores the power lines that need to be built in the given  powerLines
 * array, and returns the number of power lines stored. Assumes that the
 * powerLines array is large enough to store all required power lines.
 */
int planGrid2(Place cities[], int numCities,
              Place powerPlants[], int numPowerPlants,
              PowerLine powerLines[]) {
    // TODO: Complete this function
    return 0;
}
