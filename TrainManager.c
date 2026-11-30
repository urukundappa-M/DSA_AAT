#include "TrainManager.h"
#include <string.h>

/* The array of all trains. 'static' = visible only inside this file;
   other modules reach trains through findTrain / getTrainByIndex. */
static Train trains[NUM_TRAINS];

static void copyText(char* dest, const char* src, int size) {
    strncpy(dest, src, size - 1);
    dest[size - 1] = '\0';
}

static void setupTrain(int index, int trainNo, const char* trainName,
                       const char* source, const char* destination,
                       int totalSeats) {
    Train* t = &trains[index];
    t->trainNo = trainNo;
    copyText(t->trainName, trainName, TRAIN_NAME_LEN);
    copyText(t->source, source, CITY_LEN);
    copyText(t->destination, destination, CITY_LEN);
    t->totalSeats = (totalSeats > MAX_SEATS) ? MAX_SEATS : totalSeats;
    t->confirmedCount = 0;

    for (int i = 0; i < MAX_SEATS; i++) {
        t->seats[i].isBooked = false;
        t->seats[i].pnr = 0;
        t->seats[i].name[0] = '\0';
        t->seats[i].age = 0;
        t->seats[i].gender = ' ';
    }

    /* C has no constructors, so we must set up the empty queue ourselves. */
    initQueue(&t->waitingList);
}

/* Call once at start-up. */
void initTrains(void) {
    setupTrain(0, 101, "Demo Express",      "Bengaluru", "Chennai", 3);
    setupTrain(1, 102, "Karnataka Express", "Bengaluru", "Delhi",   5);
    setupTrain(2, 103, "Mysore Express",    "Mysuru",    "Chennai", 6);
}

/* C has no destructors: free every queue's remaining nodes explicitly. */
void cleanupTrains(void) {
    for (int i = 0; i < NUM_TRAINS; i++) {
        destroyQueue(&trains[i].waitingList);
    }
}

Train* findTrain(int trainNo) {
    for (int i = 0; i < NUM_TRAINS; i++) {
        if (trains[i].trainNo == trainNo) {
            return &trains[i];
        }
    }
    return NULL;
}

int getTrainCount(void) {
    return NUM_TRAINS;
}

Train* getTrainByIndex(int index) {
    if (index < 0 || index >= NUM_TRAINS) {
        return NULL;
    }
    return &trains[index];
}