#ifndef BOOKING_H
#define BOOKING_H

#include <stdbool.h>
#include "Train.h"



typedef enum {
    BOOKING_CONFIRMED,       
    BOOKING_WAITING,         
    BOOKING_INVALID_TRAIN,   
    BOOKING_INVALID_INPUT,   
    BOOKING_DUPLICATE,       
    BOOKING_NO_MEMORY        
} BookingStatus;

typedef struct {
    BookingStatus status;
    int pnr;                 
    int trainNo;
    int seatNo;              
    int position;            
} BookingResult;


BookingResult bookTicket(int trainNo, const char* name, int age, char gender);



typedef enum {
    CANCEL_NOT_FOUND,        
    CANCEL_CONFIRMED,        
    CANCEL_WAITING           
} CancelStatus;

typedef struct {
    CancelStatus status;
    int pnr;
    char name[NAME_LEN];     
    int trainNo;
    int seatNo;              
    int position;            
    bool promoted;           
    ConfirmedSeat promotedPassenger;   
} CancelResult;



CancelResult cancelTicket(int pnr);




bool promoteFromWaiting(Train* train, int seatIndex, ConfirmedSeat* promoted);

#endif