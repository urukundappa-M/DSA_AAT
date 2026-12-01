#ifndef DISPLAY_H
#define DISPLAY_H

#include "Train.h"
#include "Search.h"
#include "Booking.h"



void showMenu(void);
void showTrains(void);                          
void showTrainStatus(const Train* train);       
void showConfirmed(const Train* train);         
void showWaiting(const Train* train);           
void showTicket(const TicketInfo* info);        

void showBookingResult(const BookingResult* result);
void showCancelResult(const CancelResult* result);

#endif