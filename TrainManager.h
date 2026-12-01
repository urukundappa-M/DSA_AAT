#ifndef TRAIN_MANAGER_H
#define TRAIN_MANAGER_H

#include "Train.h"



void initTrains(void);



void cleanupTrains(void);


Train* findTrain(int trainNo);


int getTrainCount(void);
Train* getTrainByIndex(int index);   

#endif