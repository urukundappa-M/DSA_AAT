#include <stdio.h>
#include "Passenger.h"
#include "Train.h"
#include "TrainManager.h"
#include "Booking.h"
#include "Search.h"
#include "Display.h"
#include "Utils.h"

/* Asks for a train number. Returns the train, or NULL (after printing
   an error) if there is no such train. */
static Train* selectTrain(void) {
    int trainNo = readInt("Enter train number: ", 1, 99999);
    Train* train = findTrain(trainNo);
    if (train == NULL) {
        printf("  Error: train %d does not exist.\n", trainNo);
    }
    return train;
}

static void handleBook(void) {
    showTrains();
    Train* train = selectTrain();
    if (train == NULL) return;

    char name[NAME_LEN];
    readName("Passenger name: ", name, NAME_LEN);
    int age = readInt("Age (1-120): ", 1, 120);
    char gender = readGender("Gender (M/F/O): ");

    BookingResult result = bookTicket(train->trainNo, name, age, gender);
    showBookingResult(&result);
}

static void handleCancel(void) {
    int pnr = readInt("Enter PNR to cancel: ", 1, 999999999);

    TicketInfo info = searchByPnr(pnr);
    if (info.state == TICKET_NOT_FOUND) {
        printf("  Error: no ticket found with PNR %d.\n", pnr);
        return;
    }

    showTicket(&info);
    if (!readYesNo("Cancel this ticket? (y/n): ")) {
        printf("  Cancellation aborted.\n");
        return;
    }

    CancelResult result = cancelTicket(pnr);
    showCancelResult(&result);
}

static void handleSearch(void) {
    int pnr = readInt("Enter PNR to search: ", 1, 999999999);
    TicketInfo info = searchByPnr(pnr);
    showTicket(&info);
}

static void handleConfirmed(void) {
    Train* train = selectTrain();
    if (train != NULL) showConfirmed(train);
}

static void handleWaiting(void) {
    Train* train = selectTrain();
    if (train != NULL) showWaiting(train);
}

static void handleStatus(void) {
    Train* train = selectTrain();
    if (train != NULL) showTrainStatus(train);
}

int main(void) {
    initTrains();

    int choice;
    do {
        showMenu();
        choice = readInt("Enter your choice (1-8): ", 1, 8);

        switch (choice) {
            case 1: showTrains();      break;
            case 2: handleBook();      break;
            case 3: handleCancel();    break;
            case 4: handleSearch();    break;
            case 5: handleConfirmed(); break;
            case 6: handleWaiting();   break;
            case 7: handleStatus();    break;
            case 8: printf("\n  Thank you. Goodbye!\n"); break;
        }
    } while (choice != 8);

    /* C has no destructors: free every waiting passenger before exiting. */
    cleanupTrains();
    return 0;
}