#include "Utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

/* ---------------- PNR generation ---------------- */

static int nextPnr = 100001;

int generatePnr(void) {
    return nextPnr++;
}

/* ---------------- helpers (private to this file) ---------------- */

/* Removes leading and trailing spaces from s (in place). */
static void trim(char* s) {
    int len = (int)strlen(s);
    int start = 0;
    while (s[start] != '\0' && isspace((unsigned char)s[start])) {
        start++;
    }
    int end = len;
    while (end > start && isspace((unsigned char)s[end - 1])) {
        end--;
    }
    int newLen = end - start;
    memmove(s, s + start, newLen);
    s[newLen] = '\0';
}

/* Reads one line into buffer. Exits the program if input has ended. */
static void readLineOrExit(char* buffer, int size) {
    if (fgets(buffer, size, stdin) == NULL) {
        printf("\n  Input closed. Exiting.\n");
        exit(0);
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';          /* normal case: remove the newline */
    } else {
        /* No newline: the line was longer than the buffer (or it was the
           last line of the input). Discard whatever is left of the line. */
        int c;
        bool wasTooLong = false;
        while ((c = getchar()) != '\n' && c != EOF) {
            wasTooLong = true;
        }
        if (wasTooLong) {
            buffer[0] = '\0';            /* treat an over-long line as invalid */
        }
    }
}

/* ---------------- public input functions ---------------- */

int readInt(const char* prompt, int minValue, int maxValue) {
    char line[64];
    while (true) {
        printf("%s", prompt);
        readLineOrExit(line, (int)sizeof(line));
        trim(line);

        char* end = NULL;
        errno = 0;
        long value = strtol(line, &end, 10);

        bool ok = (line[0] != '\0') && (end != line) && (*end == '\0') &&
                  (errno == 0) && (value >= minValue) && (value <= maxValue);
        if (ok) {
            return (int)value;
        }
        printf("  Invalid input. Enter a whole number from %d to %d.\n",
               minValue, maxValue);
    }
}

void readName(const char* prompt, char* buffer, int size) {
    char line[128];
    while (true) {
        printf("%s", prompt);
        readLineOrExit(line, (int)sizeof(line));
        trim(line);

        int len = (int)strlen(line);
        bool ok = (len > 0) && (len < size);
        bool hasLetter = false;

        for (int i = 0; ok && i < len; i++) {
            unsigned char c = (unsigned char)line[i];
            if (isalpha(c)) {
                hasLetter = true;
            } else if (c != ' ') {
                ok = false;      /* digits, symbols, tabs are not allowed */
            }
        }

        if (ok && hasLetter) {
            strncpy(buffer, line, size - 1);
            buffer[size - 1] = '\0';
            return;
        }
        printf("  Invalid name. Use letters and spaces only (max %d characters).\n",
               size - 1);
    }
}

char readGender(const char* prompt) {
    char line[64];
    while (true) {
        printf("%s", prompt);
        readLineOrExit(line, (int)sizeof(line));
        trim(line);

        if (strlen(line) == 1) {
            char c = (char)toupper((unsigned char)line[0]);
            if (c == 'M' || c == 'F' || c == 'O') {
                return c;
            }
        }
        printf("  Invalid input. Enter M, F or O.\n");
    }
}

bool readYesNo(const char* prompt) {
    char line[64];
    while (true) {
        printf("%s", prompt);
        readLineOrExit(line, (int)sizeof(line));
        trim(line);

        if (strlen(line) == 1) {
            char c = (char)tolower((unsigned char)line[0]);
            if (c == 'y') return true;
            if (c == 'n') return false;
        }
        printf("  Invalid input. Enter y or n.\n");
    }
}

bool equalsIgnoreCase(const char* a, const char* b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return false;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}