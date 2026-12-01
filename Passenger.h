#ifndef PASSENGER_H
#define PASSENGER_H


#define NAME_LEN 50



typedef struct PassengerNode {
    int pnr;                    
    char name[NAME_LEN];        
    int age;
    char gender;                
    int trainNo;                
    struct PassengerNode* next; 
} PassengerNode;





PassengerNode* createPassengerNode(int pnr, const char* name, int age,
                                   char gender, int trainNo);

#endif