#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>

/* ---- PNR generation ----
   Returns a new unique PNR: 100001, 100002, 100003, ...
   A PNR is never reused, even after the ticket is cancelled. */
int generatePnr(void);

/* ---- Safe console input (keeps asking until the input is valid) ----
   If the input stream is closed (Ctrl+Z / end of file) the program exits. */

/* Reads a whole number between minValue and maxValue (inclusive). */
int readInt(const char* prompt, int minValue, int maxValue);

/* Reads a name (letters and spaces only, 1 to size-1 characters) into buffer. */
void readName(const char* prompt, char* buffer, int size);

/* Reads M, F or O (any case). Returns it in upper case. */
char readGender(const char* prompt);

/* Reads y or n (any case). Returns true for yes. */
bool readYesNo(const char* prompt);

/* ---- Text helper ----
   True if the two strings are equal ignoring upper/lower case. */
bool equalsIgnoreCase(const char* a, const char* b);

#endif