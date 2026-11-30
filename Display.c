#include "Display.h"
#include "TrainManager.h"
#include <stdio.h>

/* Prints a line of n dashes, indented by two spaces. */
static void printLine(int n) {
    printf("  ");
    for (int i = 0; i < n; i++) {
        putchar('-');
    }
    putchar('\n');
}

void showMenu(void) {
    printf("\n==========================================\n"
           "   RAILWAY WAITING LIST MANAGEMENT SYSTEM\n"
           "==========================================\n"
           " 1. Display available trains\n"
           " 2. Book a ticket\n"
           " 3. Cancel a ticket\n"
           " 4. Search ticket by PNR\n"
           " 5. Show confirmed passengers\n"
           " 6. Show waiting list\n"
           " 7. Show train occupancy and waiting status\n"
           " 8. Exit\n"
           "------------------------------------------\n");
}

void showTrains(void) {
    printf("\n  Available trains\n");
    printf("  %-8s%-20s%-12s%-12s%-8s%-8s%s\n",
           "Train", "Name", "From", "To", "Seats", "Free", "Waiting");
    printLine(75);

    for (int i = 0; i < getTrainCount(); i++) {
        const Train* t = getTrainByIndex(i);
        printf("  %-8d%-20s%-12s%-12s%-8d%-8d%d\n",
               t->trainNo, t->trainName, t->source, t->destination,
               t->totalSeats, t->totalSeats - t->confirmedCount,
               queueSize(&t->waitingList));
    }
}

void showTrainStatus(const Train* t) {
    int available = t->totalSeats - t->confirmedCount;
    int waiting = queueSize(&t->waitingList);

    printf("\n  Train %d - %s (%s -> %s)\n",
           t->trainNo, t->trainName, t->source, t->destination);
    printf("  Total seats : %d\n", t->totalSeats);
    printf("  Confirmed   : %d\n", t->confirmedCount);
    printf("  Available   : %d\n", available);
    printf("  Waiting     : %d\n", waiting);

    printf("  Seat map    : ");
    for (int i = 0; i < t->totalSeats; i++) {
        printf("%s", t->seats[i].isBooked ? "[X]" : "[ ]");
    }
    printf("   (X = booked)\n");

    printf("  Status      : ");
    if (available > 0) {
        printf("SEATS AVAILABLE\n");
    } else if (waiting > 0) {
        printf("FULL - waiting list active\n");
    } else {
        printf("FULL\n");
    }
}

void showConfirmed(const Train* t) {
    printf("\n  Confirmed passengers - Train %d (%s)\n", t->trainNo, t->trainName);

    if (t->confirmedCount == 0) {
        printf("  No confirmed passengers.\n");
        return;
    }

    printf("  %-6s%-10s%-22s%-6s%s\n", "Seat", "PNR", "Name", "Age", "Gender");
    printLine(50);

    for (int i = 0; i < t->totalSeats; i++) {
        const ConfirmedSeat* s = &t->seats[i];
        if (s->isBooked) {
            printf("  %-6d%-10d%-22s%-6d%c\n",
                   i + 1, s->pnr, s->name, s->age, s->gender);
        }
    }
}

void showWaiting(const Train* t) {
    printf("\n  Waiting list - Train %d (%s)\n", t->trainNo, t->trainName);
    displayQueue(&t->waitingList);
}

void showTicket(const TicketInfo* info) {
    if (info->state == TICKET_NOT_FOUND) {
        printf("  No ticket found with PNR %d.\n", info->pnr);
        return;
    }
    const Train* t = info->train;
    printf("\n  PNR         : %d\n", info->pnr);
    printf("  Passenger   : %s (age %d, %c)\n", info->name, info->age, info->gender);
    printf("  Train       : %d %s (%s -> %s)\n",
           t->trainNo, t->trainName, t->source, t->destination);
    if (info->state == TICKET_CONFIRMED) {
        printf("  Status      : CONFIRMED, seat %d\n", info->seatNo);
    } else {
        printf("  Status      : WAITING LIST, position WL%d\n", info->position);
    }
}

void showBookingResult(const BookingResult* r) {
    switch (r->status) {
        case BOOKING_CONFIRMED:
            printf("\n  Booking CONFIRMED.\n"
                   "  PNR: %d   Train: %d   Seat: %d\n",
                   r->pnr, r->trainNo, r->seatNo);
            break;
        case BOOKING_WAITING:
            printf("\n  Train is full. Added to WAITING LIST.\n"
                   "  PNR: %d   Train: %d   Position: WL%d\n",
                   r->pnr, r->trainNo, r->position);
            break;
        case BOOKING_INVALID_TRAIN:
            printf("  Error: train %d does not exist.\n", r->trainNo);
            break;
        case BOOKING_INVALID_INPUT:
            printf("  Error: invalid passenger details. Booking not made.\n");
            break;
        case BOOKING_DUPLICATE:
            printf("  Error: a passenger with the same name and age "
                   "already has a ticket on this train.\n");
            break;
        case BOOKING_NO_MEMORY:
            printf("  Error: out of memory. Booking not made.\n");
            break;
    }
}

void showCancelResult(const CancelResult* r) {
    switch (r->status) {
        case CANCEL_NOT_FOUND:
            printf("  Error: no ticket found with PNR %d.\n", r->pnr);
            break;
        case CANCEL_CONFIRMED:
            printf("\n  Ticket cancelled: PNR %d (%s). Seat %d on train %d is released.\n",
                   r->pnr, r->name, r->seatNo, r->trainNo);
            if (r->promoted) {
                printf("  Waiting-list promotion: PNR %d (%s) is now CONFIRMED on seat %d.\n",
                       r->promotedPassenger.pnr, r->promotedPassenger.name, r->seatNo);
            } else {
                printf("  No passengers were waiting. Seat %d is now free.\n", r->seatNo);
            }
            break;
        case CANCEL_WAITING:
            printf("\n  Waiting-list ticket cancelled: PNR %d (%s) removed from "
                   "position WL%d on train %d.\n"
                   "  Passengers behind have moved up.\n",
                   r->pnr, r->name, r->position, r->trainNo);
            break;
    }
}