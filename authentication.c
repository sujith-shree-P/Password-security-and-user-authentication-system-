#include <stdio.h>
#include <string.h>
#include <time.h>
#include "security.h"

void logAttempt(const char username[], const char result[])
{
    FILE *fp = fopen("login_history.txt", "a");

    if (fp == NULL)
        return;

    time_t now = time(NULL);

    fprintf(fp, "%s | %s | %s",
            username, result, ctime(&now));

    fclose(fp);
}

void validateLogin(void)
{
    char username[30];
    char password[50];

    printf("\nEnter username: ");
    readLine(username, sizeof(username));

    int index = findUser(username);

    if (index == -1)
    {
        printf("User not found!\n");
        logAttempt(username, "FAILED - User not found");
        return;
    }

    if (users[index].locked)
    {
        printf("Account is locked!\n");
        logAttempt(username, "BLOCKED - Account locked");
        return;
    }

    printf("Enter password: ");
    readLine(password, sizeof(password));

    unsigned long enteredHash =
        hashPassword(password, users[index].salt);

    char enteredPassword[50];

    snprintf(enteredPassword, sizeof(enteredPassword),
             "%lu", enteredHash);

    if (strcmp(enteredPassword, users[index].password) == 0)
    {
        users[index].failedAttempts = 0;

        printf("\nLogin successful! Welcome, %s.\n", username);

        logAttempt(username, "SUCCESS");
        saveUsers();
    }
    else
    {
        users[index].failedAttempts++;

        printf("\nIncorrect password!\n");
        printf("Failed attempts: %d/%d\n",
               users[index].failedAttempts, MAX_ATTEMPTS);

        logAttempt(username, "FAILED - Incorrect password");

        if (users[index].failedAttempts >= MAX_ATTEMPTS)
        {
            lockAccount(index);
        }

        saveUsers();
    }
}