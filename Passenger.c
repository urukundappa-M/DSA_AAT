#include "Passenger.h"
#include <stdlib.h>
#include <string.h>

PassengerNode* createPassengerNode(int pnr, const char* name, int age,
                                   char gender, int trainNo) {
    PassengerNode* node = (PassengerNode*)malloc(sizeof(PassengerNode));
    if (node == NULL) {
        return NULL;            
    }

    node->pnr = pnr;

    
    strncpy(node->name, name, NAME_LEN - 1);
    node->name[NAME_LEN - 1] = '\0';

    node->age = age;
    node->gender = gender;
    node->trainNo = trainNo;
    node->next = NULL;          
    return node;
}