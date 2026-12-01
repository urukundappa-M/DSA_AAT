#ifndef SEARCH_H
#define SEARCH_H

#include "Train.h"

typedef enum {
    TICKET_NOT_FOUND,
    TICKET_CONFIRMED,
    TICKET_WAITING
} TicketState;


typedef struct {
    TicketState state;
    Train* train;            
    int seatNo;              
    int position;            
    int pnr;
    char name[NAME_LEN];
    int age;
    char gender;
} TicketInfo;


TicketInfo searchByPnr(int pnr);

#endif