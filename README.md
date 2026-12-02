# Railway Waiting List Management System

A console-based railway booking application written in C. The project demonstrates
arrays, linked lists, queues, searching, duplicate detection, and automatic
waiting-list promotion.

## Features

- Display the available trains, routes, seat totals, free seats, and waiting-list sizes
- Book a ticket as confirmed or add the passenger to a waiting list
- Cancel confirmed or waiting-list tickets
- Automatically promote the first waiting passenger when a confirmed seat is released
- Search tickets by PNR
- View confirmed passengers, waiting lists, and train occupancy
- Validate names, ages, genders, train numbers, PNRs, and menu choices
- Prevent duplicate bookings by matching passenger name and age within the same train

## Available Trains

| Train number | Name | Route | Seats |
|---:|---|---|---:|
| 101 | Demo Express | Bengaluru -> Chennai | 3 |
| 102 | Karnataka Express | Bengaluru -> Delhi | 5 |
| 103 | Mysore Express | Mysuru -> Chennai | 6 |

## Menu

```text
1. Display available trains
2. Book a ticket
3. Cancel a ticket
4. Search ticket by PNR
5. Show confirmed passengers
6. Show waiting list
7. Show train occupancy and waiting status
8. Exit
```

PNRs begin at `100001` and are generated sequentially while the application is running.
Data is stored in memory only; restarting the program resets all bookings.

## Requirements

- C compiler with C99 support (GCC or MinGW-w64)
- A Windows, Linux, or macOS terminal

## Build and Run

From the project directory, compile the application with GCC:

```bash
gcc -std=c99 -Wall -Wextra -pedantic Main.c Passenger.c TrainManager.c WaitingQueue.c Booking.c Search.c Display.c Utils.c -o booking_system.exe
```

Run it:

```bash
booking_system.exe
```

On Linux or macOS, omit the `.exe` suffix:

```bash
gcc -std=c99 -Wall -Wextra -pedantic Main.c Passenger.c TrainManager.c WaitingQueue.c Booking.c Search.c Display.c Utils.c -o booking_system
./booking_system
```

## Run the Tests

The repository includes focused tests for the waiting queue and booking workflow.

### Waiting queue tests

```bash
gcc -std=c99 -Wall -Wextra -pedantic testQueue.c Passenger.c WaitingQueue.c -o testQueue.exe
testQueue.exe
```

### Booking tests

```bash
gcc -std=c99 -Wall -Wextra -pedantic test_booking.c Passenger.c TrainManager.c WaitingQueue.c Booking.c Search.c Utils.c -o test_booking.exe
test_booking.exe
```

The tests print individual pass/fail checks and return a nonzero exit status if
any check fails.

## Project Structure

| File | Purpose |
|---|---|
| `Main.c` | Console menu and application flow |
| `Train.h` | Train and confirmed-seat data structures |
| `TrainManager.c/.h` | Train initialization and lookup |
| `Passenger.c/.h` | Passenger linked-list node |
| `WaitingQueue.c/.h` | FIFO waiting queue operations |
| `Booking.c/.h` | Booking, cancellation, validation, and promotion |
| `Search.c/.h` | PNR search across confirmed and waiting records |
| `Display.c/.h` | Menu and formatted console output |
| `Utils.c/.h` | Input validation and PNR generation |
| `testQueue.c` | Waiting queue test cases |
| `test_booking.c` | Booking, cancellation, search, and promotion test cases |

## Data Structures

- **Array:** stores the fixed set of trains and each train's confirmed seats
- **Linked list:** represents passengers in the waiting queue
- **Queue:** provides FIFO waiting-list behavior
- **PNR search:** scans confirmed seats and then searches the train's waiting queue

When a confirmed ticket is cancelled, the passenger at the front of that train's
waiting list is moved into the released seat. Waiting-list cancellation removes
the passenger in place and updates the positions of passengers behind them.
