#include "Passenger.h"
#include <stdlib.h>
#include <string.h>

PassengerNode* createPassengerNode(int pnr, const char* name, int age,
                                   char gender, int trainNo) {
    PassengerNode* node = (PassengerNode*)malloc(sizeof(PassengerNode));
    if (node == NULL) {
        return NULL;            /* allocation failed */
    }

    node->pnr = pnr;

    /* Copy at most NAME_LEN - 1 characters so there is room for '\0' */
    strncpy(node->name, name, NAME_LEN - 1);
    node->name[NAME_LEN - 1] = '\0';

    node->age = age;
    node->gender = gender;
    node->trainNo = trainNo;
    node->next = NULL;          /* a new node is not linked to anything */
    return node;
}