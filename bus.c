
#include <stdio.h>
#include <string.h>
#include "bus.h"

#define TOTAL_BUSES 15

Bus buses[TOTAL_BUSES] =
{
    {"B101", "Maharashtra Express", "Pune", "Mumbai",
     "AC Sleeper", "08:00 AM", "02:00 PM", 650},

    {"B102", "Deccan Travels", "Pune", "Mumbai",
     "Non-AC Seater", "10:30 AM", "04:00 PM", 400},

    {"B103", "Shivneri Travels", "Pune", "Mumbai",
     "AC Seater", "01:00 PM", "07:00 PM", 550},

    {"B104", "Sahyadri Express", "Pune", "Nashik",
     "AC Seater", "07:00 AM", "12:00 PM", 450},

    {"B105", "Royal Travels", "Mumbai", "Nashik",
     "AC Sleeper", "09:00 PM", "03:00 AM", 700},

    {"B106", "Vidarbha Express", "Nagpur", "Amravati",
     "Non-AC Seater", "08:30 AM", "11:30 AM", 300},

    {"B107", "Konkan Travels", "Mumbai", "Ratnagiri",
     "AC Sleeper", "09:30 PM", "05:30 AM", 850},

    {"B108", "Western Express", "Kolhapur", "Pune",
     "Non-AC Seater", "06:00 AM", "11:00 AM", 350},
     {
     "B109", "Sahyadri Travels", "Pune", "Satara",
     "AC Seater", "09:00 AM", "12:00 PM", 300
     },
     {
     "B110", "Royal Express", "Pune", "Kolhapur",
     "AC Sleeper", "10:00 PM", "05:00 AM", 750
     },
     {
     "B111", "Vidarbha Travels", "Nagpur", "Pune",
     "AC Sleeper", "08:00 PM", "08:00 AM", 1100
     },
     {
     "B112", "Konkan Express", "Mumbai", "Ratnagiri",
     "Non-AC Seater", "07:00 AM", "02:00 PM", 500
     },
     {
     "B113", "Deccan Travels", "Nashik", "Pune",
     "AC Seater", "06:00 AM", "10:00 AM", 400
     },
     {
     "B114", "Maharashtra Travels", "Solapur", "Pune",
     "Non-AC Seater", "08:00 AM", "02:00 PM", 450
     },
     {
     "B115", "Orange City Express", "Amravati", "Nagpur",
     "AC Seater", "09:00 AM", "01:00 PM", 350
     }
};

void displayAvailableBuses(const char source[], const char destination[], const char journeyDate[])
{
    int i;
    int found = 0;

    printf("\n============================================\n");
    printf("             AVAILABLE BUSES\n");
    printf("============================================\n");

    printf("From: %s\n", source);
    printf("To  : %s\n", destination);
    printf("Date: %s", journeyDate);

    for (i = 0; i < TOTAL_BUSES; i++)
    {
        if (strcmp(buses[i].source, source) == 0 &&
            strcmp(buses[i].destination, destination) == 0)
        {
            found = 1;

            printf("\n--------------------------------------------\n");
            printf("Bus ID       : %s\n", buses[i].busID);
            printf("Bus Name     : %s\n", buses[i].busName);
            printf("Bus Type     : %s\n", buses[i].busType);
            printf("Departure    : %s\n", buses[i].departure);
            printf("Arrival      : %s\n", buses[i].arrival);
            printf("Fare         : Rs. %d\n", buses[i].fare);
        }
    }

    if (found == 0)
    {
        printf("\nSorry! No buses are currently listed for this route.\n");
    }

    printf("\n============================================\n");
}
