/* Standalone test for Module 1: PassengerNode + WaitingQueue (C version).
   Build and run from the project root:
     gcc -std=c99 -Wall -Wextra -Iinclude src/Passenger.c src/WaitingQueue.c tests/test_queue.c -o test_queue
     test_queue
*/

#include <stdio.h>
#include <stdlib.h>
#include "WaitingQueue.h"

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

/* Helper: add a passenger with just a PNR and name */
static void add(WaitingQueue* q, int pnr, const char* name) {
    enqueue(q, createPassengerNode(pnr, name, 20, 'M', 1));
}

int main(void) {
    WaitingQueue q;
    initQueue(&q);

    printf("Test 1: empty queue\n");
    check(isEmpty(&q), "new queue is empty");
    check(queueSize(&q) == 0, "size is 0");
    check(dequeue(&q) == NULL, "dequeue on empty returns NULL");
    check(peekFront(&q) == NULL && peekRear(&q) == NULL, "front and rear are NULL");
    check(removeByPnr(&q, 999) == false, "remove from empty returns false");

    printf("\nTest 2: enqueue 3 passengers\n");
    add(&q, 101, "Asha");
    check(peekFront(&q) == peekRear(&q), "one node: front == rear");
    add(&q, 102, "Ravi");
    add(&q, 103, "Meera");
    check(queueSize(&q) == 3, "size is 3");
    check(peekFront(&q)->pnr == 101, "front is 101");
    check(peekRear(&q)->pnr == 103, "rear is 103");
    check(getPosition(&q, 101) == 1 && getPosition(&q, 102) == 2 &&
          getPosition(&q, 103) == 3, "positions are 1, 2, 3");
    check(getPosition(&q, 555) == 0, "unknown PNR has position 0");

    printf("\nTest 3: dequeue is FIFO\n");
    PassengerNode* first = dequeue(&q);
    check(first != NULL && first->pnr == 101, "dequeued 101 first");
    free(first);
    check(queueSize(&q) == 2, "size is 2");
    check(peekFront(&q)->pnr == 102, "front moved to 102");
    check(getPosition(&q, 103) == 2, "103 moved up to position 2");

    printf("\nTest 4: remove middle and last\n");
    add(&q, 104, "Kiran");
    add(&q, 105, "Divya");         /* queue: 102 103 104 105 */
    check(removeByPnr(&q, 104), "removed middle (104)");
    check(queueSize(&q) == 3, "size is 3");
    check(getPosition(&q, 105) == 3, "105 is at position 3");
    check(peekRear(&q)->pnr == 105, "rear still 105");

    check(removeByPnr(&q, 105), "removed last (105)");
    check(peekRear(&q)->pnr == 103, "rear moved back to 103");
    check(peekRear(&q)->next == NULL, "rear->next is NULL");

    add(&q, 106, "Sana");          /* queue: 102 103 106 */
    check(peekRear(&q)->pnr == 106, "new passenger became rear");
    check(getPosition(&q, 106) == 3, "106 is at position 3");

    printf("\nTest 5: remove first\n");
    check(removeByPnr(&q, 102), "removed first (102)");
    check(peekFront(&q)->pnr == 103, "front moved to 103");
    check(queueSize(&q) == 2, "size is 2");

    printf("\nTest 6: remove a PNR that is not present\n");
    check(removeByPnr(&q, 999) == false, "returns false");
    check(queueSize(&q) == 2, "size unchanged");

    printf("\nTest 7: display\n");
    displayQueue(&q);

    printf("\nTest 8: remove until empty\n");
    check(removeByPnr(&q, 103), "removed 103");
    check(removeByPnr(&q, 106), "removed 106 (only node)");
    check(isEmpty(&q), "queue is empty");
    check(peekFront(&q) == NULL && peekRear(&q) == NULL, "front AND rear are NULL");
    displayQueue(&q);

    printf("\nTest 9: reuse after empty\n");
    add(&q, 201, "Tara");
    check(peekFront(&q) == peekRear(&q) && peekFront(&q)->pnr == 201,
          "works again after being emptied");

    printf("\nTest 10: destroyQueue frees remaining nodes\n");
    add(&q, 301, "A");
    add(&q, 302, "B");
    destroyQueue(&q);
    check(isEmpty(&q) && queueSize(&q) == 0, "queue empty after destroy");

    printf("\nResult: %d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}