#ifndef TRAIN_MANAGER_H
#define TRAIN_MANAGER_H

#include "Train.h"

/* Creates the trains with empty seats and empty waiting queues.
   Call once at program start. */
void initTrains(void);

/* Frees every passenger still waiting in any train's queue.
   C has no destructors, so call this once before the program ends. */
void cleanupTrains(void);

/* Returns the train with this number, or NULL if there is none. */
Train* findTrain(int trainNo);

/* Used to loop over all trains: index 0 .. getTrainCount() - 1. */
int getTrainCount(void);
Train* getTrainByIndex(int index);   /* NULL if index is out of range */

#endif