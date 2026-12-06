
#ifndef PASSENGER_H
#define PASSENGER_H

typedef struct
{
    char registrationID[15];
    char password[50];
    char name[50];
    char dob[15];
    int age;
    char gender[15];
    char mobile[15];

} Passenger;

void registerPassenger(void);

#endif
