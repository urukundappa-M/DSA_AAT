#ifndef TRAIN_H
#define TRAIN_H

#include <stdbool.h>
#include "Passenger.h"
#include "WaitingQueue.h"


#define MAX_SEATS 10         
#define NUM_TRAINS 3         
#define TRAIN_NAME_LEN 30
#define CITY_LEN 20


typedef struct {
    bool isBooked;           
    int pnr;
    char name[NAME_LEN];
    int age;
    char gender;
} ConfirmedSeat;



typedef struct {
    int trainNo;
    char trainName[TRAIN_NAME_LEN];
    char source[CITY_LEN];
    char destination[CITY_LEN];
    int totalSeats;          
    int confirmedCount;      
    ConfirmedSeat seats[MAX_SEATS];
    WaitingQueue waitingList;   
} Train;

#endif