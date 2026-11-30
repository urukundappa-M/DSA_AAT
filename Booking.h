#ifndef BOOKING_H
#define BOOKING_H

#include <stdbool.h>
#include "Train.h"

/* ---------------- Booking ---------------- */

typedef enum {
    BOOKING_CONFIRMED,       /* got a seat */
    BOOKING_WAITING,         /* train full, added to waiting list */
    BOOKING_INVALID_TRAIN,   /* no such train number */
    BOOKING_INVALID_INPUT,   /* empty name, bad age or bad gender */
    BOOKING_DUPLICATE,       /* same name + age already booked on this train */
    BOOKING_NO_MEMORY        /* malloc failed */
} BookingStatus;

typedef struct {
    BookingStatus status;
    int pnr;                 /* 0 if the booking failed */
    int trainNo;
    int seatNo;              /* 1-based, CONFIRMED only */
    int position;            /* 1-based waiting position, WAITING only */
} BookingResult;

/* Books a ticket: confirmed seat if one is free, otherwise the waiting queue. */
BookingResult bookTicket(int trainNo, const char* name, int age, char gender);

/* ---------------- Cancellation and promotion ---------------- */

typedef enum {
    CANCEL_NOT_FOUND,        /* invalid PNR */
    CANCEL_CONFIRMED,        /* a confirmed ticket was cancelled */
    CANCEL_WAITING           /* a waiting-list ticket was cancelled */
} CancelStatus;

typedef struct {
    CancelStatus status;
    int pnr;
    char name[NAME_LEN];     /* name of the passenger whose ticket was cancelled */
    int trainNo;
    int seatNo;              /* seat released (CONFIRMED only) */
    int position;            /* waiting position that was removed (WAITING only) */
    bool promoted;           /* true if a waiting passenger got the freed seat */
    ConfirmedSeat promotedPassenger;   /* valid only if promoted == true */
} CancelResult;

/* Cancels the ticket with this PNR (confirmed or waiting).
   For a confirmed ticket, the first waiting passenger (if any) is promoted. */
CancelResult cancelTicket(int pnr);

/* Moves the FIRST waiting passenger of 'train' into the free seat at
   seatIndex (0-based). Returns true if someone was promoted and copies
   that passenger's details into *promoted; false if the queue was empty. */
bool promoteFromWaiting(Train* train, int seatIndex, ConfirmedSeat* promoted);

#endif