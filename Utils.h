#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>




int generatePnr(void);





int readInt(const char* prompt, int minValue, int maxValue);


void readName(const char* prompt, char* buffer, int size);


char readGender(const char* prompt);


bool readYesNo(const char* prompt);



bool equalsIgnoreCase(const char* a, const char* b);

#endif