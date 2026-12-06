
#include <stdio.h>
#include <string.h>
#include "auth.h"

int loginPassenger(char loggedInID[])
{
    FILE *fp;

    char enteredID[15];
    char enteredPassword[50];

    char fileID[15];
    char filePassword[50];
    char name[50];
    char dob[15];
    char gender[15];
    char mobile[15];
    int age;

    int found = 0;

    printf("\n====================================\n");
    printf("          PASSENGER LOGIN\n");
    printf("====================================\n");

    printf("Enter Registration ID: ");
    scanf("%14s", enteredID);

    printf("Enter Password: ");
    scanf("%49s", enteredPassword);

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    fp = fopen("passengers.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo registered passengers found.\n");
        return 0;
    }

    while (fscanf(fp, "%14[^|]|%49[^|]|%49[^|]|%14[^|]|%d|%14[^|]|%14[^\n]\n",
                  fileID,
                  filePassword,
                  name,
                  dob,
                  &age,
                  gender,
                  mobile) == 7)
    {
        if (strcmp(enteredID, fileID) == 0 &&
            strcmp(enteredPassword, filePassword) == 0)
        {
            strcpy(loggedInID, fileID);
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found)
    {
        printf("\nLogin successful!\n");
        printf("Welcome, %s!\n", name);
        return 1;
    }
    else
    {
        printf("\nInvalid Registration ID or Password.\n");
        return 0;
    }
}
