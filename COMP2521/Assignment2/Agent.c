// Implementation of the Agent ADT

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Agent.h"
#include "Map.h"

// This struct stores information about an individual agent and can be
// used to store information that the agent needs to remember.
struct agent {
    char *name;
    int startLocation;
    int location;
    int maxStamina; // max stamina
    int stamina;    // current stamina
    int strategy;
    Map map;
    int *visited; // adding one to the city index to identify how many times 
                  // that city has been visited
                  // visited[city ID] = no. of times visited that city;
    int *DFSvisited; // array corresponding to whether each city has been visited or not
                     // initialised to 0, DFSvisited[city ID] = 0, if > 0: city has been visited
                     // if loop thru and all elements > 0, all the cities has been visited at least once
    int *fullDFSpath; // stores the whole DFS path
    int DFStarcker; // tracks the index of the fullDFSpath array in the DfsFullPathStore function
    int moveTracker; // tracks the index of the fullDFSpath array in the chooseDfsMove function 
    bool getDFSpath; // true if new DFS path shld be genenerated, false otherwise
    bool firstPath; // true when first DFS path is yet to be generated, false otherwise

};

static Move chooseRandomMove(Agent agent, Map m);
static int filterRoads(Agent agent, Road roads[], int numRoads,
                       Road legalRoads[]);
static Move chooseClvMove(Agent agent, Map m); 
static int minNumInArray(int *arr, int len);
static Move chooseDfsMove(Agent agent, Map m);
static void DfsFullPathStore(Map m, Agent agent, int agentLocation);
static bool allCitiesVisited(Map m, int *visited);
static int minVisitedInLegalArr(int *visited, Road *legalRoads, 
                                int minVisitedInLegal, int numLegalRoads);
static int minVisitedCounter(int *visited, Road *legalRoads, 
                             int minVisitedInLegal, int numLegalRoads);
static Move moveToLeastVisited(int *visited, Road *legalRoads, 
                               int minVisitedInLegal, int numLegalRoads);
static int DMVstore(int *visited, Road *legalRoads, 
                     int minVisitedInLegal, int numLegalRoads,
                     int *duplicatesMinVisited, int numDMV);
static int minStaminaInDMV(int *visited, Road *legalRoads, 
                     int minVisitedInLegal, int numLegalRoads,
                     int *duplicatesMinVisited, int numDMV);
                     
static int minStaminaCounter(int *visited, Road *legalRoads, 
                             int minVisitedInLegal, int numLegalRoads,
                             int *duplicatesMinVisited, int numDMV, int minStamina);
static Move moveToLeastStamina(int *visited, Road *legalRoads, 
                               int minVisitedInLegal, int numLegalRoads,
                               int *duplicatesMinVisited, int numDMV, int minStamina);
static Move moveToLowestId(int *visited, Road *legalRoads, 
                           int minVisitedInLegal, int numLegalRoads,
                           int *duplicatesMinVisited, int numDMV, 
                           int minStamina, int counter2, int *duplicatesMinStamina);


/**
 * Creates a new agent
 */
Agent AgentNew(int start, int stamina, int strategy, Map m, char *name) {
    if (start >= MapNumCities(m)) {
        fprintf(stderr, "error: starting city (%d) is invalid\n", start);
        exit(EXIT_FAILURE);
    }
    
    Agent agent = malloc(sizeof(struct agent));
    if (agent == NULL) {
        fprintf(stderr, "error: out of memory\n");
        exit(EXIT_FAILURE);
    }
    
    agent->startLocation = start;
    agent->location = start;
    agent->maxStamina = stamina;
    agent->stamina = stamina;
    agent->strategy = strategy;
    agent->map = m;
    agent->name = strdup(name);
    agent->DFStarcker = 0;
    agent->moveTracker = 1;
    agent->getDFSpath = true;
    agent->firstPath = true;
    
    // use calloc to initialise the visited array to 0s first
    agent->visited = calloc(MapNumCities(m), sizeof(int));
    agent->DFSvisited = calloc(MapNumCities(m), sizeof(int));
    agent->fullDFSpath = calloc(MapNumCities(m)*3, sizeof(int));

    return agent;
}

/**
 * Frees all memory associated with the agent
 * NOTE: You should not free the map because the map is owned by the
 *       main program, and the main program will free it
 */
void AgentFree(Agent agent) {
    free(agent->name);
    free(agent->visited);
    free(agent->DFSvisited);
    free(agent->fullDFSpath);
    free(agent);
}

////////////////////////////////////////////////////////////////////////
// Making moves

/**
 * Calculates the agent's next move
 */
Move AgentGetNextMove(Agent agent, Map m) {
    switch (agent->strategy) {
        case STATIONARY: return (Move){agent->location, 0};
        case RANDOM:     return chooseRandomMove(agent, m);
        case CHEAPEST_LEAST_VISITED: return chooseClvMove(agent, m);
        case DFS: return chooseDfsMove(agent, m);
        default:
            printf("error: strategy not implemented yet\n");
            exit(EXIT_FAILURE);
    }
}

static Move chooseRandomMove(Agent agent, Map m) {
    Road *roads = malloc(MapNumCities(m) * sizeof(Road));
    Road *legalRoads = malloc(MapNumCities(m) * sizeof(Road));

    // Get all roads to adjacent cities
    int numRoads = MapGetRoadsFrom(m, agent->location, roads);

    // Filter out roads that the agent does not have enough stamina for
    int numLegalRoads = filterRoads(agent, roads, numRoads, legalRoads);

    Move move;
    // if there are any legal roads
    if (numLegalRoads > 0) {
        // Sort the roads using insertion sort
        // sorts the legal roads in ascending order 
        // of the city ID that each road goes to
        // legalRoads[city ID] = road; (which is an edge)
        for (int i = 1; i < numLegalRoads; i++) {
            Road r = legalRoads[i];
            int j = i;
            while (j > 0 && r.to < legalRoads[j - 1].to) {
                legalRoads[j] = legalRoads[j - 1];
                j--;
            }
            legalRoads[j] = r;
        }
        
        // nextMove is randomly chosen from the legal roads
        int k = rand() % numLegalRoads;
        move = (Move){legalRoads[k].to, legalRoads[k].length};
    } else {
        // The agent must stay in the same location
        move = (Move){agent->location, 0};
    }
    
    free(legalRoads);
    free(roads);
    return move;
}

// Takes an array with all the possible roads and puts the ones the agent
// has enough stamina for into the legalRoads array
// Returns the number of legal roads
static int filterRoads(Agent agent, Road roads[], int numRoads,
                       Road legalRoads[]) {
    int numLegalRoads = 0;
    for (int i = 0; i < numRoads; i++) {
        // if the length of the road is less than or equal to the stamina,
        // it is a legal road and can be added to the legalRoads array
        if (roads[i].length <= agent->stamina) {
            // stores then increments
            legalRoads[numLegalRoads++] = roads[i];
        }
    }
    return numLegalRoads;
}

/**
 * Executes a given move by updating the agent's internal state
 */
void AgentMakeNextMove(Agent agent, Move move) {
    if (move.to == agent->location) {
        agent->stamina = agent->maxStamina;
    } else {
        agent->stamina -= move.staminaCost;
    }
    agent->location = move.to;
    
    // TODO: You may need to add to this to handle different strategies
}

////////////////////////////////////////////////////////////////////////
// Gets information about the agent
// NOTE: It is expected that these functions do not need to be modified

/**
 * Gets the name of the agent
 */
char *AgentName(Agent agent) {
    return agent->name;
}

/**
 * Gets the current location of the agent
 */
int AgentLocation(Agent agent) {
    return agent->location;
}

/**
 * Gets the amount of stamina the agent currently has
 */
int AgentStamina(Agent agent) {
    return agent->stamina;
}

////////////////////////////////////////////////////////////////////////
// Learning information

/**
 * Tells the agent where the thief is
 */
void AgentGainInfo(Agent agent, int thiefLocation) {

}

////////////////////////////////////////////////////////////////////////
// Displaying state

/**
 * Prints information about the agent (for debugging purposes)
 */
void AgentShow(Agent agent) {
    // TODO: You can implement this function however you want
    //       You can leave this function blank if you want
}

////////////////////////////////////////////////////////////////////////

// function that executes the CHEAPEST_LEAST_VISITED strategy
// agent moves to the adj city they have visited least number of times
// if > 1 same least visited, least stamina required to reach that city
// if > 1 same least stamina, lowest city ID chosen
static Move chooseClvMove(Agent agent, Map m) {

    Road *roads = malloc(MapNumCities(m) * sizeof(Road));
    Road *legalRoads = malloc(MapNumCities(m) * sizeof(Road));
    // array to store multiple cities with the same no. of least visits
    // duplicatesMinVisited[index] = city ID
    int *duplicatesMinVisited = malloc(MapNumCities(m) * sizeof(int));
    // array to store multiple cities with the same no. of least visits + min stamina
    // duplicatesMinStamina[index] = city ID
    int *duplicatesMinStamina = malloc(MapNumCities(m) * sizeof(int));

    // Get all roads to adjacent cities
    int numRoads = MapGetRoadsFrom(m, agent->location, roads);

    // Filter out roads that the agent does not have enough stamina for
    int numLegalRoads = filterRoads(agent, roads, numRoads, legalRoads);
    // adding one to the city index to identify how many times that city
    // has been visited
    // visited[city ID] = no. of times visited that city;
    agent->visited[agent->location]++;
    
    Move move;
    // if there are any legal roads
    if (numLegalRoads > 0) {
        // Sort the roads using insertion sort
        for (int i = 1; i < numLegalRoads; i++) {
            Road r = legalRoads[i];
            int j = i;
            while (j > 0 && r.to < legalRoads[j - 1].to) {
                legalRoads[j] = legalRoads[j - 1];
                j--;
            }
            legalRoads[j] = r;
        }
        
        // initialising the min value of visits first
        int minVisitedInLegal = agent->visited[legalRoads[0].to];
        int numDMV = 0; // duplicatesMinVisited array index
        
        // finds the common cities in both legalRoads[] and visited[]
        // finds the min
        minVisitedInLegal = minVisitedInLegalArr(agent->visited, legalRoads, minVisitedInLegal, numLegalRoads);

        // checking if there are duplicates (i.e. same no. of min visits)
        int counter = minVisitedCounter(agent->visited, legalRoads, minVisitedInLegal, numLegalRoads);
        
        // no duplicates, thus move to that least visited city
        if (counter == 1) {
            move = moveToLeastVisited(agent->visited, legalRoads, minVisitedInLegal, numLegalRoads);
        } else {
            // if there are duplicates for minVisited, store duplicated city destinations in
            // duplicatesMinVisited array
            numDMV = DMVstore(agent->visited, legalRoads, minVisitedInLegal, 
                              numLegalRoads, duplicatesMinVisited, numDMV);

            // finding the minStamina from all the cities in the DMV array to initialise it
            // then lopping through the DMV array to find the actual minStamina in all the duplicates
            int minStamina = minStaminaInDMV(agent->visited, legalRoads, minVisitedInLegal, 
                                             numLegalRoads, duplicatesMinVisited, numDMV);

            // checking if there are duplicates (i.e. same amount of min stamina) using the minStamina
            // obtained above
            int counter2 = minStaminaCounter(agent->visited, legalRoads, minVisitedInLegal, 
                                             numLegalRoads, duplicatesMinVisited, numDMV, minStamina);

            
            if (counter2 == 1) {
                // no duplicates, hence move to that city which requires the least stamina
                move = moveToLeastStamina(agent->visited, legalRoads, minVisitedInLegal, 
                                          numLegalRoads, duplicatesMinVisited, numDMV, minStamina);
            } else { 
                // stores all the duplicated minStamina cities into duplicatesMinStamina
                // array from which the city with the min city ID is filtered out
                // move to that city with the lowest ID
                move = moveToLowestId(agent->visited, legalRoads, minVisitedInLegal,
                                      numLegalRoads, duplicatesMinVisited, numDMV, 
                                      minStamina, counter2, duplicatesMinStamina);
            }
        }
    } else {
        // The agent must stay in the same location
        move = (Move){agent->location, 0};
    }
    free(legalRoads);
    free(roads);
    free(duplicatesMinVisited);
    free(duplicatesMinStamina);
    return move;
}

// function to find common cities in both legalRoads[] and visited[]
// and find the least number of times any city has been visited
// returns the min visited number
static int minVisitedInLegalArr(int *visited, Road *legalRoads, 
                                int minVisitedInLegal, int numLegalRoads) {
    for (int i = 1; i < numLegalRoads; i++) {
        if (visited[legalRoads[i].to] < minVisitedInLegal) {
            minVisitedInLegal = visited[legalRoads[i].to];
        }
    }
    return minVisitedInLegal;
}

// it then returns a counter which checks if there are duplicates for the min value of visits
// i.e: counter = 1, no duplicates
// counter > 1, duplicates
static int minVisitedCounter(int *visited, Road *legalRoads, 
                             int minVisitedInLegal, int numLegalRoads) {
    int counter = 0;
    for (int i = 0; i < numLegalRoads; i++) {
        if (visited[legalRoads[i].to] == minVisitedInLegal) {
            counter++;
        }
    }
    return counter;
}

// no duplicates, thus move to that least visited city
static Move moveToLeastVisited(int *visited, Road *legalRoads, 
                               int minVisitedInLegal, int numLegalRoads) {
    Move move;
    for (int i = 0; i < numLegalRoads; i++) {
        if (visited[legalRoads[i].to] == minVisitedInLegal) {
            move = (Move){legalRoads[i].to, legalRoads[i].length};
        }
    }
    return move;
}

// storing the min visited duplicates in duplicatesMinVisited array
static int DMVstore(int *visited, Road *legalRoads, 
                     int minVisitedInLegal, int numLegalRoads,
                     int *duplicatesMinVisited, int numDMV) {
    // looping through visited array to find the min city and
    // append it to duplicatesMinVisited aray
    for (int j = 0; j < numLegalRoads; j++) {
        if (visited[legalRoads[j].to] == minVisitedInLegal) {
            duplicatesMinVisited[numDMV++] = legalRoads[j].to;
        }
    }
    return numDMV;
} 

// finding the minStamina from all the cities in the DMV array
static int minStaminaInDMV(int *visited, Road *legalRoads, 
                     int minVisitedInLegal, int numLegalRoads,
                     int *duplicatesMinVisited, int numDMV) {
    int minStamina = 0; // initialising min stamina
    // looping through to find a min stamina to initialise first
    for (int j = 0; j < numLegalRoads; j++) {
        // if the respective legalRoads.to(city) is found
        if (duplicatesMinVisited[0] == legalRoads[j].to) {
            minStamina = legalRoads[j].length;
            break;
        }
    }

    // finding the min stamina out of all the cities in the duplicatesMinVisited array
    for (int k = 0; k < numDMV; k++) {
        for (int j = 0; j < numLegalRoads; j++) {
            if (duplicatesMinVisited[k] == legalRoads[j].to) {
                if (legalRoads[j].length < minStamina){
                    minStamina = legalRoads[j].length;
                }
            }
        }
    }
    return minStamina;

}

// checking if there are duplicates (i.e. same amount of min stamina)
// if counter2 = 1 (No duplicates)
// if counter2 > 2 (Duplicates)
static int minStaminaCounter(int *visited, Road *legalRoads, 
                             int minVisitedInLegal, int numLegalRoads,
                             int *duplicatesMinVisited, int numDMV, int minStamina) {
    int counter2 = 0;
    for (int k = 0; k < numDMV; k++) {
        for (int j = 0; j < numLegalRoads; j++) {
            if (duplicatesMinVisited[k] == legalRoads[j].to) {
                if (legalRoads[j].length == minStamina){
                    counter2++;
                }
            }
        }
    }
    return counter2;
}

// function to run when there are no duplicated minStamina, hence move
// to that city which requires the least stamina
static Move moveToLeastStamina(int *visited, Road *legalRoads, 
                               int minVisitedInLegal, int numLegalRoads,
                               int *duplicatesMinVisited, int numDMV, 
                               int minStamina) {
    Move move;
    for (int k = 0; k < numDMV; k++) {
        for (int j = 0; j < numLegalRoads; j++) {
            if (duplicatesMinVisited[k] == legalRoads[j].to) {
                if (legalRoads[j].length == minStamina){
                    move = (Move){legalRoads[j].to, legalRoads[j].length};
                }
            }
        }
    }
    return move;
}

// function to return the minimum number in an array 
// when passed in the array and its length
static int minNumInArray(int *arr, int len) {
    int min = arr[0];
    for (int i = 0; i < len; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    return min;
}

// function that stores all the duplicated minStamina cities into duplicatesMinStamina
// array from which the city with the min city ID is filtered out
// move to that city with the lowest ID
static Move moveToLowestId(int *visited, Road *legalRoads, 
                           int minVisitedInLegal, int numLegalRoads,
                           int *duplicatesMinVisited, int numDMV, 
                           int minStamina, int counter2, 
                           int *duplicatesMinStamina) {
    int numDMS = 0;
    Move move;
    // duplicates add them to the duplicatesMinStamina array
    for (int k = 0; k < numDMV; k++) {
        for (int j = 0; j < numLegalRoads; j++) {
                if (duplicatesMinVisited[k] == legalRoads[j].to) {
                    if (legalRoads[j].length == minStamina){
                        duplicatesMinStamina[numDMS++] = duplicatesMinVisited[k];
                    }
                }
        }
    }
    // finding the city with the lowest ID in duplicatesMinStamina array
    // moving to that city
    for (int i = 0; i < numLegalRoads; i++) {
        if (legalRoads[i].to == minNumInArray(duplicatesMinStamina, counter2)) {
            move = (Move) {legalRoads[i].to, legalRoads[i].length};
        }
    }
    return move;
}


// the execute the DFS strategy which includes moving
static Move chooseDfsMove(Agent agent, Map m) {
    Road *roads = malloc(MapNumCities(m) * sizeof(Road));

    // Get all roads to adjacent cities
    int numRoads = MapGetRoadsFrom(m, agent->location, roads);
    // int preNum = 0;
    Move move;

    // if a new path needs to be generated, either first run or 
    // after one full DFS cycle
    if (agent->getDFSpath == true) {
        // the first run 
        if (agent->firstPath) {
            DfsFullPathStore(agent->map, agent, agent->location);
            agent->firstPath = false;
        } else {
            // consecutive runs start from the last city in the previously
            // generated DFS path, so have to save it
            int finalCity = agent->fullDFSpath[agent->moveTracker-1];
            // reinitialising the trackers
            agent->DFStarcker = 0;
            agent->moveTracker = 1;

            // resetting the two arrays used in DfsFullPathStore function to 0
            for (int i = 0; i < MapNumCities(m); i++) {
                agent->DFSvisited[i] = 0;
            }
            for (int i = 0; i < MapNumCities(m)*3; i++) {
                agent->fullDFSpath[i] = 0;
            }
            // calling the function again to generate a new DFS path by passing in the 
            // last city from the prev run
            DfsFullPathStore(agent->map, agent, finalCity);
        }
        
    }
    // initialing length of path to 0
    int length = 0;
    // initialising the index in the roads array
    int j = 0;
    for (j = 0; j < numRoads; j++) {
        // finding the index for the corresonding road index
        if (agent->fullDFSpath[agent->moveTracker] == roads[j].to) {
            length = roads[j].length;
            break;
        }
    }
    // if the stamina is sufficient to move to that city 
    if (agent->stamina >= length) {
        // move to the city next in line in the fullDFSpath array
        move = (Move){agent->fullDFSpath[agent->moveTracker], length};
        // only increment when you move to that city
        agent->moveTracker++;
    } else {
        // stay stationary to regain stamina for a turn 
        move = (Move){agent->location, 0};
    }
    
    // if the tracker of the agent moving on the generated DFS path
    // is more than or equal to that of the full array length of the 
    // original generated DFS path, trigger a new path to be generated 
    // as all the cities have been visited
    if (agent->moveTracker >= agent->DFStarcker) {
        agent->getDFSpath = true;
    } else {
        // else continue on tht same path till finish
        agent->getDFSpath = false;
    }

    free(roads);
    return move;
}

// function that generates the full DFS path, including backtracking 
// for the DFS strategy
static void DfsFullPathStore(Map m, Agent agent, int agentLocation) {

    // setting current location as visited
    agent->DFSvisited[agentLocation]++;
    // adding to the full path (without backtracking)
    agent->fullDFSpath[agent->DFStarcker++] = agentLocation;

    for (int i = 0; i < MapNumCities(m); i++) {
        // if that road is ajd to the agent's curr location
        if (MapContainsRoad(m, agentLocation, i)) {
            // if that city has not been visited 
            if (agent->DFSvisited[i] == 0) { 
                // call the function recursively to backtrack
                DfsFullPathStore(m, agent, i);
                // if all the cities are visited, return as DFS is complete
                if (allCitiesVisited(m, agent->DFSvisited)) {
                    return;
                }
                // else, add the backtracked cities into the same fullDFSpath 
                // array to get the full path
                agent->fullDFSpath[agent->DFStarcker++] = agentLocation;
            } 
        }
    }
    return;
}

// returns true if all the cities are visited in the passed in array
// returns false if even one city is not visited
static bool allCitiesVisited(Map m, int *visited) {
    for (int i = 0; i < MapNumCities(m); i++) {
        // if a city has not been visited
        if (visited[i] == 0) {
            return false;
        }
    }
    return true;
}
