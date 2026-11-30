#ifndef WAITING_QUEUE_H
#define WAITING_QUEUE_H

#include <stdbool.h>
#include "Passenger.h"

/* FIFO waiting list implemented manually as a singly linked list.
   front = oldest passenger (next to be promoted)
   rear  = newest passenger (last in line) */
typedef struct {
    PassengerNode* front;   /* first node, or NULL if empty */
    PassengerNode* rear;    /* last node, or NULL if empty */
    int count;              /* number of passengers waiting */
} WaitingQueue;

/* Must be called once before using a queue. */
void initQueue(WaitingQueue* q);

/* Frees every remaining node. Call when the queue is no longer needed. */
void destroyQueue(WaitingQueue* q);

bool isEmpty(const WaitingQueue* q);
int  queueSize(const WaitingQueue* q);

/* Adds node at the rear. The queue takes ownership of the node. */
void enqueue(WaitingQueue* q, PassengerNode* node);

/* Detaches and returns the front node (NULL if empty).
   The CALLER now owns the node and must free() it. */
PassengerNode* dequeue(WaitingQueue* q);

/* Returns the node with this PNR, or NULL. Does not remove it. */
PassengerNode* findByPnr(const WaitingQueue* q, int pnr);

/* 1-based position in the queue (WL1, WL2, ...), or 0 if not found. */
int getPosition(const WaitingQueue* q, int pnr);

/* Unlinks AND frees the node with this PNR (first, middle or last).
   Returns true if found and removed, false otherwise. */
bool removeByPnr(WaitingQueue* q, int pnr);

/* Prints the waiting list as a table with positions. */
void displayQueue(const WaitingQueue* q);

/* Read-only access to the end nodes (used for testing). */
const PassengerNode* peekFront(const WaitingQueue* q);
const PassengerNode* peekRear(const WaitingQueue* q);

#endif