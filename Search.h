#ifndef SEARCH_H
#define SEARCH_H

#include "Train.h"

typedef enum {
    TICKET_NOT_FOUND,
    TICKET_CONFIRMED,
    TICKET_WAITING
} TicketState;

/* Everything we can tell about a ticket once its PNR is found. */
typedef struct {
    TicketState state;
    Train* train;            /* train the ticket belongs to (NULL if not found) */
    int seatNo;              /* 1-based seat number (CONFIRMED only, else 0) */
    int position;            /* 1-based waiting position (WAITING only, else 0) */
    int pnr;
    char name[NAME_LEN];
    int age;
    char gender;
} TicketInfo;

/* Looks for the PNR in every train: first the seat array, then the queue. */
TicketInfo searchByPnr(int pnr);

#endif