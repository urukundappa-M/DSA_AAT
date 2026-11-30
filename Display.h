#ifndef DISPLAY_H
#define DISPLAY_H

#include "Train.h"
#include "Search.h"
#include "Booking.h"

/* Everything here only PRINTS. Nothing changes the data. */

void showMenu(void);
void showTrains(void);                          /* overview table of all trains */
void showTrainStatus(const Train* train);       /* occupancy, seat map, waiting count */
void showConfirmed(const Train* train);         /* confirmed passengers of one train */
void showWaiting(const Train* train);           /* waiting list with positions */
void showTicket(const TicketInfo* info);        /* result of a PNR search */

void showBookingResult(const BookingResult* result);
void showCancelResult(const CancelResult* result);

#endif