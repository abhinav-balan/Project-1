
#include <stdio.h>
#include <string.h>
#include "bus.h"

#define TOTAL_BUSES 15
Bus buses[TOTAL_BUSES] =
{
    {"B101", "Maharashtra Express", "Pune", "Mumbai",
     "AC Sleeper", "08:00 AM", "02:00 PM", 650, 36, 36},

    {"B102", "Deccan Travels", "Pune", "Mumbai",
     "Non-AC Seater", "10:30 AM", "04:00 PM", 400, 45, 45},

    {"B103", "Shivneri Travels", "Pune", "Mumbai",
     "AC Seater", "01:00 PM", "07:00 PM", 550, 40, 40},

    {"B104", "Sahyadri Express", "Pune", "Nashik",
     "AC Seater", "07:00 AM", "12:00 PM", 450, 40, 40},

    {"B105", "Royal Travels", "Mumbai", "Nashik",
     "AC Sleeper", "09:00 PM", "03:00 AM", 700, 36, 36},

    {"B106", "Vidarbha Express", "Nagpur", "Amravati",
     "Non-AC Seater", "08:30 AM", "11:30 AM", 300, 45, 45},

    {"B107", "Konkan Travels", "Mumbai", "Ratnagiri",
     "AC Sleeper", "09:30 PM", "05:30 AM", 850, 36, 36},

    {"B108", "Western Express", "Kolhapur", "Pune",
     "Non-AC Seater", "06:00 AM", "11:00 AM", 350, 45, 45},

    {"B109", "Sahyadri Travels", "Pune", "Satara",
     "AC Seater", "09:00 AM", "12:00 PM", 300, 40, 40},

    {"B110", "Royal Express", "Pune", "Kolhapur",
     "AC Sleeper", "10:00 PM", "05:00 AM", 750, 36, 36},

    {"B111", "Vidarbha Travels", "Nagpur", "Pune",
     "AC Sleeper", "08:00 PM", "08:00 AM", 1100, 36, 36},

    {"B112", "Konkan Express", "Mumbai", "Ratnagiri",
     "Non-AC Seater", "07:00 AM", "02:00 PM", 500, 45, 45},

    {"B113", "Deccan Travels", "Nashik", "Pune",
     "AC Seater", "06:00 AM", "10:00 AM", 400, 40, 40},

    {"B114", "Maharashtra Travels", "Solapur", "Pune",
     "Non-AC Seater", "08:00 AM", "02:00 PM", 450, 45, 45},

    {"B115", "Orange City Express", "Amravati", "Nagpur",
     "AC Seater", "09:00 AM", "01:00 PM", 350, 40, 40}
};


int isSeatBooked(const char busID[], const char date[], const char seatID[])
{
    FILE *fp = fopen("bookings.txt", "r");
    char pID[15], bID[10], bookedDate[15], bookedSeat[6];
    int fare;

    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%14s %9s %14s %5s %d",
                  pID, bID, bookedDate, bookedSeat, &fare) == 5)
    {
        if (strcmp(busID, bID) == 0 &&
            strcmp(date, bookedDate) == 0 &&
            strcmp(seatID, bookedSeat) == 0)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int countBookedSeats(const char busID[], const char date[])
{
    FILE *fp = fopen("bookings.txt", "r");
    char pID[15], bID[10], bookedDate[15], seatID[6];
    int fare, count = 0;

    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%14s %9s %14s %5s %d",
                  pID, bID, bookedDate, seatID, &fare) == 5)
    {
        if (strcmp(busID, bID) == 0 &&
            strcmp(date, bookedDate) == 0)
            count++;
    }

    fclose(fp);
    return count;
}


void displayAvailableBuses(const char source[],
                           const char destination[],
                           const char journeyDate[])
{
    int i, found = 0, available;

    printf("\n========== AVAILABLE BUSES ==========\n");
    printf("From: %s\nTo: %s\nDate: %s\n",
           source, destination, journeyDate);

    for (i = 0; i < TOTAL_BUSES; i++)
    {
        if (strcmp(buses[i].source, source) == 0 &&
            strcmp(buses[i].destination, destination) == 0)
        {
            found = 1;
            available = buses[i].totalSeats -
                        countBookedSeats(buses[i].busID, journeyDate);

            printf("\n----------------------------------\n");
            printf("Bus ID      : %s\n", buses[i].busID);
            printf("Bus Name    : %s\n", buses[i].busName);
            printf("Bus Type    : %s\n", buses[i].busType);
            printf("Departure   : %s\n", buses[i].departure);
            printf("Arrival     : %s\n", buses[i].arrival);
            printf("Fare        : Rs. %d\n", buses[i].fare);
            printf("Total Seats : %d\n", buses[i].totalSeats);
            printf("Available   : %d\n", available);
        }
    }

    if (!found)
        printf("\nNo buses found for this route.\n");

    printf("\n====================================\n");
}


void bookBusTicket(const char source[], const char destination[],
                   const char journeyDate[], const char passengerID[])
{
    int i, j, busIndex = -1, count;
    char busID[10], input[20], seatID[6];
    char prefix[3], selectedSeats[45][6];
    FILE *fp;

    printf("\nEnter Bus ID: ");
    fgets(busID, sizeof(busID), stdin);
    busID[strcspn(busID, "\n")] = '\0';

    for (i = 0; i < TOTAL_BUSES; i++)
    {
        if (strcmp(buses[i].busID, busID) == 0 &&
            strcmp(buses[i].source, source) == 0 &&
            strcmp(buses[i].destination, destination) == 0)
        {
            busIndex = i;
            break;
        }
    }

    if (busIndex == -1)
    {
        printf("\nInvalid Bus ID!\n");
        return;
    }

    Bus *b = &buses[busIndex];

    if (strstr(b->busType, "Sleeper") != NULL)
        strcpy(prefix, "SL");
    else
        strcpy(prefix, "SE");

    printf("\n========== SEAT LAYOUT ==========\n");

    for (i = 1; i <= b->totalSeats; i++)
    {
        sprintf(seatID, "%s%02d", prefix, i);

        printf("%-10s", seatID);

        if (isSeatBooked(b->busID, journeyDate, seatID))
            printf("[Booked]\n");
        else
            printf("[Available]\n");
    }

    printf("\nEnter number of seats to book: ");
    fgets(input, sizeof(input), stdin);

    if (sscanf(input, "%d", &count) != 1 ||
        count < 1 || count > b->totalSeats)
    {
        printf("\nInvalid number of seats!\n");
        return;
    }

    if (count > b->totalSeats -
        countBookedSeats(b->busID, journeyDate))
    {
        printf("\nNot enough seats available!\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        while (1)
        {
            printf("Enter seat ID %d: ", i + 1);
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\n")] = '\0';

            if (strlen(input) >= sizeof(seatID))
            {
                printf("Invalid seat ID!\n");
                continue;
            }

            strcpy(seatID, input);

            int valid = 0;

            for (j = 1; j <= b->totalSeats; j++)
            {
                char temp[6];
                sprintf(temp, "%s%02d", prefix, j);

                if (strcmp(temp, seatID) == 0)
                    valid = 1;
            }

            if (!valid)
            {
                printf("Invalid seat number!\n");
                continue;
            }

            if (isSeatBooked(b->busID, journeyDate, seatID))
            {
                printf("Seat already booked! Choose another.\n");
                continue;
            }

            for (j = 0; j < i; j++)
            {
                if (strcmp(selectedSeats[j], seatID) == 0)
                    break;
            }

            if (j != i)
            {
                printf("You already selected this seat!\n");
                continue;
            }

            strcpy(selectedSeats[i], seatID);
            break;
        }
    }

    fp = fopen("bookings.txt", "a");

    if (fp == NULL)
    {
        printf("\nUnable to save booking!\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        fprintf(fp, "%s %s %s %s %d\n",
                passengerID, b->busID, journeyDate,
                selectedSeats[i], b->fare);
    }

    fclose(fp);

    printf("\n========== BOOKING CONFIRMED ==========\n");
    printf("Passenger ID : %s\n", passengerID);
    printf("Bus          : %s\n", b->busName);
    printf("Journey Date : %s\n", journeyDate);
    printf("Seats Booked : %d\n", count);

    for (i = 0; i < count; i++)
        printf("Seat         : %s\n", selectedSeats[i]);

    printf("Total Fare   : Rs. %d\n", count * b->fare);
    printf("=======================================\n");
}

void viewMyBookings(const char passengerID[])
{
    FILE *fp;
    char pID[15], bID[10], date[15], seatID[6];
    int fare, found = 0, total = 0;

    fp = fopen("bookings.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo bookings found!\n");
        return;
    }

    printf("\n========== MY BOOKINGS ==========\n");
    printf("Passenger ID: %s\n", passengerID);

    while (fscanf(fp, "%14s %9s %14s %5s %d",
                  pID, bID, date, seatID, &fare) == 5)
    {
        if (strcmp(pID, passengerID) == 0)
        {
            found = 1;

            printf("\nBus ID       : %s\n", bID);
            printf("Journey Date : %s\n", date);
            printf("Seat Number  : %s\n", seatID);
            printf("Ticket Fare  : Rs. %d\n", fare);

            total += fare;
        }
    }

    fclose(fp);

    if (!found)
    {
        printf("\nYou have no active bookings.\n");
    }
    else
    {
        printf("\n---------------------------------\n");
        printf("Total Amount: Rs. %d\n", total);
    }

    printf("=================================\n");
}


void cancelTicket(const char passengerID[])
{
    FILE *fp, *temp;
    char pID[15], bID[10], date[15], seatID[6];
    char cancelBus[10], cancelDate[15], cancelSeat[6];
    int fare, found = 0, refund = 0;
    int fee, cancelledFare;

    fp = fopen("bookings.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo bookings available to cancel.\n");
        return;
    }

    printf("\n========== CANCEL TICKET ==========\n");

    printf("Enter Bus ID: ");
    fgets(cancelBus, sizeof(cancelBus), stdin);
    cancelBus[strcspn(cancelBus, "\n")] = '\0';

    printf("Enter Journey Date (DD/MM/YYYY): ");
    fgets(cancelDate, sizeof(cancelDate), stdin);
    cancelDate[strcspn(cancelDate, "\n")] = '\0';

    printf("Enter Seat ID: ");
    fgets(cancelSeat, sizeof(cancelSeat), stdin);
    cancelSeat[strcspn(cancelSeat, "\n")] = '\0';

    temp = fopen("bookings_temp.txt", "w");

    if (temp == NULL)
    {
        printf("\nUnable to process cancellation.\n");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%14s %9s %14s %5s %d",
                  pID, bID, date, seatID, &fare) == 5)
    {
        if (!found &&
            strcmp(pID, passengerID) == 0 &&
            strcmp(bID, cancelBus) == 0 &&
            strcmp(date, cancelDate) == 0 &&
            strcmp(seatID, cancelSeat) == 0)
        {
            found = 1;
            cancelledFare = fare;
            fee = (fare * 10) / 100;
            refund = fare - fee;
        }
        else
        {
            fprintf(temp, "%s %s %s %s %d\n",
                    pID, bID, date, seatID, fare);
        }
    }

    fclose(fp);
    fclose(temp);

    if (!found)
    {
        remove("bookings_temp.txt");
        printf("\nBooking not found! Check your details.\n");
        return;
    }

    if (remove("bookings.txt") != 0)
    {
        remove("bookings_temp.txt");
        printf("\nUnable to update booking records.\n");
        return;
    }

    if (rename("bookings_temp.txt", "bookings.txt") != 0)
    {
        printf("\nUnable to complete cancellation.\n");
        return;
    }

    printf("\n========== CANCELLATION SUCCESSFUL ==========\n");
    printf("Cancelled Seat : %s\n", cancelSeat);
    printf("Ticket Fare    : Rs. %d\n", cancelledFare);
    printf("Cancellation Fee: Rs. %d\n", fee);
    printf("Refund Amount  : Rs. %d\n", refund);
    printf("=============================================\n");
}
