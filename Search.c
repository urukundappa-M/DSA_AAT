#include "Search.h"
#include "TrainManager.h"
#include <string.h>

static void copyName(char* dest, const char* src) {
    strncpy(dest, src, NAME_LEN - 1);
    dest[NAME_LEN - 1] = '\0';
}

/* Time: O(T * (S + W)) for T trains, S seats per train, W waiting passengers. */
TicketInfo searchByPnr(int pnr) {
    TicketInfo info;
    info.state = TICKET_NOT_FOUND;
    info.train = NULL;
    info.seatNo = 0;
    info.position = 0;
    info.pnr = pnr;
    info.name[0] = '\0';
    info.age = 0;
    info.gender = ' ';

    for (int t = 0; t < getTrainCount(); t++) {
        Train* train = getTrainByIndex(t);

        /* 1) Look in the confirmed seats (array) */
        for (int s = 0; s < train->totalSeats; s++) {
            const ConfirmedSeat* seat = &train->seats[s];
            if (seat->isBooked && seat->pnr == pnr) {
                info.state = TICKET_CONFIRMED;
                info.train = train;
                info.seatNo = s + 1;
                copyName(info.name, seat->name);
                info.age = seat->age;
                info.gender = seat->gender;
                return info;
            }
        }

        /* 2) Look in this train's waiting queue (linked list) */
        const PassengerNode* node = findByPnr(&train->waitingList, pnr);
        if (node != NULL) {
            info.state = TICKET_WAITING;
            info.train = train;
            info.position = getPosition(&train->waitingList, pnr);
            copyName(info.name, node->name);
            info.age = node->age;
            info.gender = node->gender;
            return info;
        }
    }
    return info;    /* not found in any train */
}