
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "routes.h"
#include "bus.h"

#define TOTAL_CITIES 15

char cities[TOTAL_CITIES][40] =
{
    "Pune", "Mumbai", "Nagpur", "Nashik", "Kolhapur",
    "Satara", "Solapur", "Sangli", "Chhatrapati Sambhajinagar",
    "Amravati", "Thane", "Ahilyanagar", "Ratnagiri",
    "Jalgaon", "Latur"
};

int isLeapYear(int year)
{
    return (year % 400 == 0 ||
           (year % 4 == 0 && year % 100 != 0));
}

int validateJourneyDate(int day, int month, int year)
{
    int daysInMonth[] =
    {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (year < 1 || month < 1 || month > 12)
        return 0;

    if (isLeapYear(year))
        daysInMonth[1] = 29;

    if (day < 1 || day > daysInMonth[month - 1])
        return 0;

    time_t now = time(NULL);
    struct tm *today = localtime(&now);

    if (today == NULL)
        return 0;

    int currentYear = today->tm_year + 1900;
    int currentMonth = today->tm_mon + 1;
    int currentDay = today->tm_mday;

    if (year < currentYear ||
        (year == currentYear && month < currentMonth) ||
        (year == currentYear && month == currentMonth &&
         day < currentDay))
        return 0;

    return 1;
}

void displayCities(void)
{
    int i;

    printf("\n========== AVAILABLE CITIES ==========\n");

    for (i = 0; i < TOTAL_CITIES; i++)
        printf("%2d. %s\n", i + 1, cities[i]);

    printf("======================================\n");
}

void searchRoutes(int bookingMode, const char passengerID[])
{
    int source, destination;
    char dateInput[20];
    int day, month, year;
    char extra;
    int ch;

    printf("\n========== SEARCH BUS ROUTES ==========\n");

    displayCities();

    printf("\nEnter starting city number: ");
    if (scanf("%d", &source) != 1)
    {
        printf("\nInvalid input!\n");
        while ((ch = getchar()) != '\n' && ch != EOF);
        return;
    }

    printf("Enter destination city number: ");
    if (scanf("%d", &destination) != 1)
    {
        printf("\nInvalid input!\n");
        while ((ch = getchar()) != '\n' && ch != EOF);
        return;
    }

    while ((ch = getchar()) != '\n' && ch != EOF);

    if (source < 1 || source > TOTAL_CITIES ||
        destination < 1 || destination > TOTAL_CITIES)
    {
        printf("\nInvalid city selection!\n");
        return;
    }

    if (source == destination)
    {
        printf("\nSource and destination cannot be the same!\n");
        return;
    }

    while (1)
    {
        printf("\nEnter journey date (DD/MM/YYYY): ");

        if (fgets(dateInput, sizeof(dateInput), stdin) == NULL)
            return;

        if (sscanf(dateInput, "%d/%d/%d %c",
                   &day, &month, &year, &extra) == 3 &&
            validateJourneyDate(day, month, year))
            break;

        printf("\nInvalid date! Enter a valid current or future date.\n");
    }

    dateInput[strcspn(dateInput, "\n")] = '\0';

    printf("\n========== SELECTED ROUTE ==========\n");
    printf("Starting City : %s\n", cities[source - 1]);
    printf("Destination   : %s\n", cities[destination - 1]);

    displayAvailableBuses(cities[source - 1],
                          cities[destination - 1],
                          dateInput);

    if (bookingMode == 1)
    {
        bookBusTicket(cities[source - 1],
                      cities[destination - 1],
                      dateInput,
                      passengerID);
    }
}
