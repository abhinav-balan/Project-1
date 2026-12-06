
#include <stdio.h>
#include "passenger.h"
#include "routes.h"
#include "auth.h"

int main()
{
    int choice;
    int loginStatus;
    int dashboardChoice;

    char loggedInID[15];

    do
    {
        printf("\n====================================\n");
        printf("   MAHARASHTRA BUS BOOKING SYSTEM\n");
        printf("====================================\n");

        printf("\n1. Passenger Registration");
        printf("\n2. Passenger Login");
        printf("\n3. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        switch (choice)
        {
            case 1:
                registerPassenger();
                break;

            case 2:
                loginStatus = loginPassenger(loggedInID);

                if (loginStatus == 1)
                {
                    do
                    {
                        printf("\n====================================\n");
                        printf("       PASSENGER DASHBOARD\n");
                        printf("====================================\n");

                        printf("\nLogged in as: %s\n", loggedInID);

                        printf("\n1. Search Available Buses");
                        printf("\n2. Book Bus Tickets");
                        printf("\n3. View My Bookings");
                        printf("\n4. Cancel Ticket");
                        printf("\n5. Check Seat Availability");
                        printf("\n6. Logout");

                        printf("\n\nEnter your choice: ");
                        scanf("%d", &dashboardChoice);

                        ch = getchar();
                        while (ch != '\n' && ch != EOF)
                        {
                            ch = getchar();
                        }

                        switch (dashboardChoice)
                        {
                            case 1:
                                displayRoutes();
                                break;

                            case 2:
                                printf("\nTicket booking will be added later.\n");
                                break;

                            case 3:
                                printf("\nBooking history will be added later.\n");
                                break;

                            case 4:
                                printf("\nCancellation will be added later.\n");
                                break;

                            case 5:
                                printf("\nSeat availability will be added later.\n");
                                break;

                            case 6:
                                printf("\nLogged out successfully!\n");
                                break;

                            default:
                                printf("\nInvalid choice! Select between 1 and 6.\n");
                        }

                    } while (dashboardChoice != 6);
                }

                break;

            case 3:
                printf("\nThank you for using our system!\n");
                break;

            default:
                printf("\nInvalid choice! Select between 1 and 3.\n");
        }

    } while (choice != 3);

    return 0;
}
