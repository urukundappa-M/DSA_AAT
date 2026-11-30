#ifndef PASSENGER_H
#define PASSENGER_H

/* Maximum length of a passenger name (including the '\0' terminator) */
#define NAME_LEN 50

/* One node of the singly linked list.
   The same structure is used for a passenger waiting in the queue. */
typedef struct PassengerNode {
    int pnr;                    /* unique ticket ID */
    char name[NAME_LEN];        /* passenger name */
    int age;
    char gender;                /* 'M', 'F' or 'O' */
    int trainNo;                /* train this passenger booked */
    struct PassengerNode* next; /* link to the node BEHIND this one */
} PassengerNode;

/* Allocates a node with malloc, fills it, sets next = NULL.
   Returns NULL if memory allocation fails.
   The CALLER owns the node and must free() it
   (or hand it to a queue, which then owns it). */
PassengerNode* createPassengerNode(int pnr, const char* name, int age,
                                   char gender, int trainNo);

#endif