#include "Booking.h"
#include "TrainManager.h"
#include "Search.h"
#include "Utils.h"
#include <stdlib.h>
#include <string.h>

#define MIN_AGE 1
#define MAX_AGE 120

static void copyName(char* dest, const char* src) {
    strncpy(dest, src, NAME_LEN - 1);
    dest[NAME_LEN - 1] = '\0';
}

static int findFreeSeat(const Train* train) {
    for (int i = 0; i < train->totalSeats; i++) {
        if (!train->seats[i].isBooked) {
            return i;
        }
    }
    return -1;
}

static void fillSeat(Train* train, int seatIndex, int pnr, const char* name,
                     int age, char gender) {
    ConfirmedSeat* seat = &train->seats[seatIndex];
    seat->isBooked = true;
    seat->pnr = pnr;
    copyName(seat->name, name);
    seat->age = age;
    seat->gender = gender;
    train->confirmedCount++;
}

static void freeSeat(Train* train, int seatIndex) {
    ConfirmedSeat* seat = &train->seats[seatIndex];
    seat->isBooked = false;
    seat->pnr = 0;
    seat->name[0] = '\0';
    seat->age = 0;
    seat->gender = ' ';
    train->confirmedCount--;
}



static bool isDuplicate(const Train* train, const char* name, int age) {
    for (int i = 0; i < train->totalSeats; i++) {
        const ConfirmedSeat* s = &train->seats[i];
        if (s->isBooked && s->age == age && equalsIgnoreCase(s->name, name)) {
            return true;
        }
    }
    for (const PassengerNode* p = peekFront(&train->waitingList);
         p != NULL; p = p->next) {
        if (p->age == age && equalsIgnoreCase(p->name, name)) {
            return true;
        }
    }
    return false;
}



BookingResult bookTicket(int trainNo, const char* name, int age, char gender) {
    BookingResult result;
    result.status = BOOKING_INVALID_TRAIN;
    result.pnr = 0;
    result.trainNo = trainNo;
    result.seatNo = 0;
    result.position = 0;

    
    Train* train = findTrain(trainNo);
    if (train == NULL) {
        return result;
    }

    
    bool validGender = (gender == 'M' || gender == 'F' || gender == 'O');
    if (name == NULL || name[0] == '\0' ||
        age < MIN_AGE || age > MAX_AGE || !validGender) {
        result.status = BOOKING_INVALID_INPUT;
        return result;
    }

    
    if (isDuplicate(train, name, age)) {
        result.status = BOOKING_DUPLICATE;
        return result;
    }

    
    int seatIndex = findFreeSeat(train);
    if (seatIndex != -1) {
        int pnr = generatePnr();
        fillSeat(train, seatIndex, pnr, name, age, gender);
        result.status = BOOKING_CONFIRMED;
        result.pnr = pnr;
        result.seatNo = seatIndex + 1;
        return result;
    }

    
    PassengerNode* node = createPassengerNode(0, name, age, gender, trainNo);
    if (node == NULL) {
        result.status = BOOKING_NO_MEMORY;
        return result;
    }
    node->pnr = generatePnr();
    enqueue(&train->waitingList, node);

    result.status = BOOKING_WAITING;
    result.pnr = node->pnr;
    result.position = queueSize(&train->waitingList);   
    return result;
}



bool promoteFromWaiting(Train* train, int seatIndex, ConfirmedSeat* promoted) {
    PassengerNode* node = dequeue(&train->waitingList);   
    if (node == NULL) {
        return false;                                     
    }
    fillSeat(train, seatIndex, node->pnr, node->name, node->age, node->gender);
    *promoted = train->seats[seatIndex];
    free(node);     
    return true;
}



CancelResult cancelTicket(int pnr) {
    CancelResult result;
    result.status = CANCEL_NOT_FOUND;
    result.pnr = pnr;
    result.name[0] = '\0';
    result.trainNo = 0;
    result.seatNo = 0;
    result.position = 0;
    result.promoted = false;
    result.promotedPassenger.isBooked = false;
    result.promotedPassenger.pnr = 0;
    result.promotedPassenger.name[0] = '\0';
    result.promotedPassenger.age = 0;
    result.promotedPassenger.gender = ' ';

    TicketInfo info = searchByPnr(pnr);
    if (info.state == TICKET_NOT_FOUND) {
        return result;                       
    }

    Train* train = info.train;
    result.trainNo = train->trainNo;
    copyName(result.name, info.name);

    if (info.state == TICKET_CONFIRMED) {
        int seatIndex = info.seatNo - 1;
        freeSeat(train, seatIndex);
        result.status = CANCEL_CONFIRMED;
        result.seatNo = info.seatNo;

        
        result.promoted = promoteFromWaiting(train, seatIndex,
                                             &result.promotedPassenger);
    } else {
        
        removeByPnr(&train->waitingList, pnr);
        result.status = CANCEL_WAITING;
        result.position = info.position;
    }
    return result;
}