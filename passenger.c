
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "passenger.h"

// Function to read text input
void readLine(char message[], char input[], int size)
{
    printf("%s", message);

    if (fgets(input, size, stdin) != NULL)
    {
        input[strcspn(input, "\n")] = '\0';
    }
}

// Generate a unique registration ID
int generateRegistrationID(void)
{
    FILE *fp;
    char line[200];
    int lastID = 1000;
    int currentID;

    fp = fopen("passengers.txt", "r");

    if (fp != NULL)
    {
        while (fgets(line, sizeof(line), fp) != NULL)
        {
            if (sscanf(line, "MH%d|", &currentID) == 1)
            {
                if (currentID > lastID)
                {
                    lastID = currentID;
                }
            }
        }

        fclose(fp);
    }

    return lastID + 1;
}

// Passenger registration function
void registerPassenger(void)
{
    Passenger p;
    char ageInput[10];
    char genderChoice[10];
    int id;

    printf("\n====================================\n");
    printf("       PASSENGER REGISTRATION\n");
    printf("====================================\n");

    // Generate registration ID
    id = generateRegistrationID();

    sprintf(p.registrationID, "MH%d", id);

    // Take passenger details
    readLine("Enter passenger name: ", p.name, sizeof(p.name));

    readLine("Enter date of birth (DD/MM/YYYY): ",
             p.dob, sizeof(p.dob));

    // Validate age
    do
    {
        readLine("Enter age: ", ageInput, sizeof(ageInput));

        if (sscanf(ageInput, "%d", &p.age) != 1 ||
            p.age <= 0 || p.age > 120)
        {
            printf("Please enter a valid age.\n");
            p.age = 0;
        }

    } while (p.age == 0);

    // Gender selection
    do
    {
        printf("\nSelect Gender:\n");
        printf("M - Male\n");
        printf("F - Female\n");
        printf("O - Other\n");

        readLine("Enter your choice: ",
                 genderChoice, sizeof(genderChoice));

        genderChoice[0] = toupper((unsigned char)genderChoice[0]);

        if (genderChoice[1] != '\0')
        {
            genderChoice[0] = 'X';
        }

        if (genderChoice[0] == 'M')
        {
            strcpy(p.gender, "Male");
        }
        else if (genderChoice[0] == 'F')
        {
            strcpy(p.gender, "Female");
        }
        else if (genderChoice[0] == 'O')
        {
            strcpy(p.gender, "Other");
        }
        else
        {
            printf("Invalid choice! Enter M, F or O.\n");
        }

    } while (genderChoice[0] != 'M' &&
             genderChoice[0] != 'F' &&
             genderChoice[0] != 'O');

    readLine("Enter mobile number: ",
             p.mobile, sizeof(p.mobile));

    // Create password
    do
    {
        readLine("Create your password: ",
                 p.password, sizeof(p.password));

        if (strlen(p.password) < 4)
        {
            printf("Password must contain at least 4 characters.\n");
        }

    } while (strlen(p.password) < 4);

    // Save passenger details
    FILE *fp = fopen("passengers.txt", "a");

    if (fp == NULL)
    {
        printf("\nError! Unable to save passenger details.\n");
        return;
    }

    fprintf(fp, "%s|%s|%s|%s|%d|%s|%s\n",
            p.registrationID,
            p.password,
            p.name,
            p.dob,
            p.age,
            p.gender,
            p.mobile);

    fclose(fp);

    // Display registration details
    printf("\n====================================\n");
    printf("     REGISTRATION SUCCESSFUL!\n");
    printf("====================================\n");

    printf("Registration ID : %s\n", p.registrationID);
    printf("Passenger Name  : %s\n", p.name);
    printf("Date of Birth   : %s\n", p.dob);
    printf("Age             : %d\n", p.age);
    printf("Gender          : %s\n", p.gender);
    printf("Mobile Number   : %s\n", p.mobile);

    printf("\nPlease remember your Registration ID and password.\n");
    printf("====================================\n");
}
