/* Integration test: booking, waiting list, cancellation, promotion, search.
   Build and run from the project root:
     gcc -std=c99 -Wall -Wextra -Iinclude src/Passenger.c src/WaitingQueue.c src/TrainManager.c src/Utils.c src/Search.c src/Booking.c tests/test_booking.c -o test_booking
     test_booking
*/

#include <stdio.h>
#include "TrainManager.h"
#include "Booking.h"
#include "Search.h"

static int passed = 0;
static int failed = 0;

static void check(bool condition, const char* description) {
    if (condition) {
        printf("  [PASS] %s\n", description);
        passed++;
    } else {
        printf("  [FAIL] %s\n", description);
        failed++;
    }
}

static const char* names[] = {"Alpha", "Bravo", "Charlie", "Delta", "Echo",
                              "Foxtrot", "Golf", "Hotel", "India", "Juliet",
                              "Kilo"};

int main(void) {
    initTrains();
    Train* t101 = findTrain(101);   /* 3 seats */
    Train* t102 = findTrain(102);   /* 5 seats */
    Train* t103 = findTrain(103);   /* 6 seats */

    printf("Test 1: invalid inputs\n");
    check(findTrain(999) == NULL, "train 999 does not exist");
    check(bookTicket(999, "Zed", 30, 'M').status == BOOKING_INVALID_TRAIN,
          "booking on invalid train is rejected");
    check(bookTicket(101, "", 30, 'M').status == BOOKING_INVALID_INPUT,
          "empty name rejected");
    check(bookTicket(101, "Zed", 0, 'M').status == BOOKING_INVALID_INPUT,
          "age 0 rejected");
    check(bookTicket(101, "Zed", 121, 'M').status == BOOKING_INVALID_INPUT,
          "age 121 rejected");
    check(bookTicket(101, "Zed", 30, 'X').status == BOOKING_INVALID_INPUT,
          "gender X rejected");
    check(cancelTicket(100001).status == CANCEL_NOT_FOUND,
          "cancel with invalid PNR (nothing booked yet)");
    check(t101->confirmedCount == 0 && isEmpty(&t101->waitingList),
          "failed bookings changed nothing");

    printf("\nTest 2: sample run - 3 seats, 5 passengers\n");
    BookingResult r1 = bookTicket(101, "Asha", 21, 'F');
    BookingResult r2 = bookTicket(101, "Ravi", 22, 'M');
    BookingResult r3 = bookTicket(101, "Meera", 20, 'F');
    check(r1.status == BOOKING_CONFIRMED && r1.seatNo == 1 && r1.pnr == 100001,
          "passenger 1 confirmed, seat 1, PNR 100001");
    check(r2.status == BOOKING_CONFIRMED && r2.seatNo == 2 && r2.pnr == 100002,
          "passenger 2 confirmed, seat 2, PNR 100002");
    check(r3.status == BOOKING_CONFIRMED && r3.seatNo == 3 && r3.pnr == 100003,
          "passenger 3 confirmed, seat 3, PNR 100003");
    BookingResult r4 = bookTicket(101, "Kiran", 23, 'M');
    BookingResult r5 = bookTicket(101, "Divya", 21, 'F');
    check(r4.status == BOOKING_WAITING && r4.position == 1 && r4.pnr == 100004,
          "passenger 4 waiting at WL1, PNR 100004");
    check(r5.status == BOOKING_WAITING && r5.position == 2 && r5.pnr == 100005,
          "passenger 5 waiting at WL2, PNR 100005");
    check(t101->confirmedCount == 3 && queueSize(&t101->waitingList) == 2,
          "3 confirmed, 2 waiting");

    printf("\nTest 3: duplicate booking\n");
    check(bookTicket(101, "asha", 21, 'F').status == BOOKING_DUPLICATE,
          "same name (any case) and age, already confirmed -> rejected");
    check(bookTicket(101, "Divya", 21, 'F').status == BOOKING_DUPLICATE,
          "same name and age, already waiting -> rejected");
    check(queueSize(&t101->waitingList) == 2, "duplicates were not added");

    printf("\nTest 4: search by PNR\n");
    TicketInfo s1 = searchByPnr(100002);
    check(s1.state == TICKET_CONFIRMED && s1.seatNo == 2 && s1.train == t101,
          "100002 is confirmed on seat 2 of train 101");
    TicketInfo s2 = searchByPnr(100005);
    check(s2.state == TICKET_WAITING && s2.position == 2,
          "100005 is waiting at position 2");
    check(searchByPnr(999999).state == TICKET_NOT_FOUND,
          "unknown PNR is not found");

    printf("\nTest 5: cancel confirmed ticket -> automatic promotion\n");
    CancelResult c1 = cancelTicket(100002);
    check(c1.status == CANCEL_CONFIRMED && c1.seatNo == 2,
          "100002 cancelled, seat 2 freed");
    check(c1.promoted && c1.promotedPassenger.pnr == 100004,
          "first waiting passenger (100004) was promoted");
    check(t101->seats[1].isBooked && t101->seats[1].pnr == 100004,
          "seat 2 now holds PNR 100004");
    check(t101->confirmedCount == 3 && queueSize(&t101->waitingList) == 1,
          "3 confirmed, 1 waiting");
    check(getPosition(&t101->waitingList, 100005) == 1,
          "second waiting passenger (100005) moved to position 1");
    check(searchByPnr(100002).state == TICKET_NOT_FOUND,
          "cancelled PNR can no longer be found");
    check(cancelTicket(100002).status == CANCEL_NOT_FOUND,
          "cancelling the same PNR twice is rejected");

    printf("\nTest 6: cancel waiting-list ticket (only one waiting)\n");
    CancelResult c2 = cancelTicket(100005);
    check(c2.status == CANCEL_WAITING && c2.position == 1,
          "100005 cancelled from WL1");
    check(isEmpty(&t101->waitingList), "waiting queue is empty");
    check(peekFront(&t101->waitingList) == NULL &&
          peekRear(&t101->waitingList) == NULL, "front and rear are NULL");

    printf("\nTest 7: cancel confirmed ticket when nobody is waiting\n");
    CancelResult c3 = cancelTicket(100001);
    check(c3.status == CANCEL_CONFIRMED && !c3.promoted, "cancelled, no promotion");
    check(!t101->seats[0].isBooked && t101->confirmedCount == 2, "seat 1 is free");
    BookingResult r6 = bookTicket(101, "Tara", 30, 'F');
    check(r6.status == BOOKING_CONFIRMED && r6.seatNo == 1,
          "new booking takes the free seat 1");

    printf("\nTest 8: every train has an independent queue\n");
    bool allConfirmed = true;
    for (int i = 0; i < 5; i++) {
        if (bookTicket(102, names[i], 31 + i, 'M').status != BOOKING_CONFIRMED)
            allConfirmed = false;
    }
    check(allConfirmed, "train 102: 5 seats filled");
    check(bookTicket(102, names[5], 40, 'M').status == BOOKING_WAITING,
          "train 102: 6th passenger waits");
    check(queueSize(&t102->waitingList) == 1, "train 102 has 1 waiting");
    check(queueSize(&t101->waitingList) == 0 && queueSize(&t103->waitingList) == 0,
          "trains 101 and 103 queues are unaffected");

    printf("\nTest 9: cancel first, middle and last waiting passengers\n");
    bool fill103 = true;
    for (int i = 0; i < 6; i++) {
        if (bookTicket(103, names[i], 40 + i, 'F').status != BOOKING_CONFIRMED)
            fill103 = false;
    }
    check(fill103, "train 103: 6 seats filled");

    int wl[5];
    bool waitOk = true;
    for (int i = 0; i < 5; i++) {
        BookingResult r = bookTicket(103, names[6 + i], 50 + i, 'M');
        wl[i] = r.pnr;
        if (r.status != BOOKING_WAITING || r.position != i + 1) waitOk = false;
    }
    check(waitOk && queueSize(&t103->waitingList) == 5,
          "5 passengers waiting (WL1..WL5)");

    check(cancelTicket(wl[2]).status == CANCEL_WAITING, "cancelled MIDDLE (WL3)");
    check(getPosition(&t103->waitingList, wl[3]) == 3 &&
          getPosition(&t103->waitingList, wl[4]) == 4,
          "those behind moved up (WL4->WL3, WL5->WL4)");

    check(cancelTicket(wl[4]).status == CANCEL_WAITING, "cancelled LAST (old WL5)");
    check(peekRear(&t103->waitingList)->pnr == wl[3],
          "rear moved back to the previous node");
    check(peekRear(&t103->waitingList)->next == NULL, "rear->next is NULL");

    check(cancelTicket(wl[0]).status == CANCEL_WAITING, "cancelled FIRST (WL1)");
    check(peekFront(&t103->waitingList)->pnr == wl[1],
          "front moved to the next node");
    check(queueSize(&t103->waitingList) == 2, "2 left waiting");

    /* Cancel any confirmed seat on train 103 -> the new front is promoted */
    int confirmedPnr = 0;
    for (int i = 0; i < t103->totalSeats; i++) {
        if (t103->seats[i].isBooked) { confirmedPnr = t103->seats[i].pnr; break; }
    }
    CancelResult c5 = cancelTicket(confirmedPnr);
    check(c5.promoted && c5.promotedPassenger.pnr == wl[1],
          "cancelling a confirmed seat promotes the new front (old WL2)");
    check(getPosition(&t103->waitingList, wl[3]) == 1,
          "last remaining passenger is now WL1");

    /* C has no destructors: free the passengers still waiting */
    cleanupTrains();

    printf("\nResult: %d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}