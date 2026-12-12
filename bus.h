
#ifndef BUS_H
#define BUS_H

typedef struct
{
    char busID[10];
    char busName[50];
    char source[40];
    char destination[40];
    char busType[20];
    char departure[15];
    char arrival[15];
    int fare;
    int totalSeats;
    int availableSeats;

} Bus;

void displayAvailableBuses(const char source[], const char destination[], const char journeyDate[]);

void bookBusTicket(const char source[], const char destination[],
                   const char journeyDate[], const char passengerID[]);

void viewMyBookings(const char passengerID[]);

void cancelTicket(const char passengerID[]);

#endif
