#ifndef TRAIN_H
#define TRAIN_H

#include <stdbool.h>
#include "Passenger.h"
#include "WaitingQueue.h"

/* #define (not const int) because C needs a true constant for array sizes */
#define MAX_SEATS 10         /* size of every train's seat array */
#define NUM_TRAINS 3         /* number of trains in the system */
#define TRAIN_NAME_LEN 30
#define CITY_LEN 20

/* One entry of a train's seat array. Seat number = array index + 1. */
typedef struct {
    bool isBooked;           /* false = seat is free */
    int pnr;
    char name[NAME_LEN];
    int age;
    char gender;
} ConfirmedSeat;

/* A train owns its seats (array) and its own waiting queue (linked list).
   Every train has an independent queue. */
typedef struct {
    int trainNo;
    char trainName[TRAIN_NAME_LEN];
    char source[CITY_LEN];
    char destination[CITY_LEN];
    int totalSeats;          /* <= MAX_SEATS */
    int confirmedCount;      /* number of booked seats */
    ConfirmedSeat seats[MAX_SEATS];
    WaitingQueue waitingList;   /* passengers waiting for a seat on THIS train */
} Train;

#endif