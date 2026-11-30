#include "WaitingQueue.h"
#include <stdio.h>
#include <stdlib.h>

void initQueue(WaitingQueue* q) {
    q->front = NULL;
    q->rear = NULL;
    q->count = 0;
}

/* Walk from front, freeing each node.
   Save 'next' BEFORE freeing, because we cannot read a freed node. */
void destroyQueue(WaitingQueue* q) {
    PassengerNode* current = q->front;
    while (current != NULL) {
        PassengerNode* nextNode = current->next;
        free(current);
        current = nextNode;
    }
    q->front = NULL;
    q->rear = NULL;
    q->count = 0;
}

bool isEmpty(const WaitingQueue* q) {
    return q->front == NULL;
}

int queueSize(const WaitingQueue* q) {
    return q->count;
}

/* O(1): the rear pointer lets us add without walking the list. */
void enqueue(WaitingQueue* q, PassengerNode* node) {
    if (node == NULL) {
        return;
    }
    node->next = NULL;          /* new last node points to nothing */

    if (q->rear == NULL) {      /* queue was empty */
        q->front = node;
        q->rear = node;         /* single node: front == rear */
    } else {
        q->rear->next = node;   /* old last node links to the new one */
        q->rear = node;         /* rear moves to the new node */
    }
    q->count++;
}

/* O(1): remove from the front. */
PassengerNode* dequeue(WaitingQueue* q) {
    if (q->front == NULL) {
        return NULL;            /* empty queue */
    }
    PassengerNode* removed = q->front;
    q->front = q->front->next;  /* front moves to the second node */

    if (q->front == NULL) {     /* we just removed the only node */
        q->rear = NULL;         /* IMPORTANT: rear must be reset too */
    }

    removed->next = NULL;       /* detach it fully from the list */
    q->count--;
    return removed;             /* caller must free it */
}

PassengerNode* findByPnr(const WaitingQueue* q, int pnr) {
    PassengerNode* current = q->front;
    while (current != NULL) {
        if (current->pnr == pnr) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int getPosition(const WaitingQueue* q, int pnr) {
    int position = 1;
    PassengerNode* current = q->front;
    while (current != NULL) {
        if (current->pnr == pnr) {
            return position;
        }
        current = current->next;
        position++;
    }
    return 0;                   /* not in this queue */
}

/* Two pointers: 'current' is the node being checked,
   'previous' is the node just before it (needed to re-link around it). */
bool removeByPnr(WaitingQueue* q, int pnr) {
    PassengerNode* previous = NULL;
    PassengerNode* current = q->front;

    while (current != NULL && current->pnr != pnr) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        return false;           /* PNR not in this queue */
    }

    /* Step 1: unlink 'current' from the list */
    if (current == q->front) {
        q->front = current->next;           /* removing the first node */
    } else {
        previous->next = current->next;     /* removing a middle or last node */
    }

    /* Step 2: fix rear if we removed the last node */
    if (current == q->rear) {
        q->rear = previous;                 /* NULL if it was the only node */
    }

    /* Step 3: free memory and update the count */
    free(current);
    q->count--;
    return true;
}

void displayQueue(const WaitingQueue* q) {
    if (q->front == NULL) {
        printf("  Waiting list is empty.\n");
        return;
    }

    printf("  %-10s%-10s%-22s%-6s%s\n", "Position", "PNR", "Name", "Age", "Gender");
    printf("  ------------------------------------------------------\n");

    int position = 1;
    for (PassengerNode* p = q->front; p != NULL; p = p->next) {
        char label[16];
        snprintf(label, sizeof(label), "WL%d", position);
        printf("  %-10s%-10d%-22s%-6d%c\n", label, p->pnr, p->name, p->age, p->gender);
        position++;
    }
}

const PassengerNode* peekFront(const WaitingQueue* q) {
    return q->front;
}

const PassengerNode* peekRear(const WaitingQueue* q) {
    return q->rear;
}