#include <stdio.h>
#include "security.h"

void viewHistory(void)
{
    FILE *fp = fopen("login_history.txt", "r");
    char line[200];

    printf("\n========== LOGIN HISTORY ==========\n");

    if (fp == NULL)
    {
        printf("No login history available.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        printf("%s", line);
    }

    fclose(fp);
}

void accountStatus(void)
{
    char username[30];

    printf("\nEnter username: ");
    readLine(username, sizeof(username));

    int index = findUser(username);

    if (index == -1)
    {
        printf("User not found!\n");
        return;
    }

    printf("\n========== ACCOUNT STATUS ==========\n");

    printf("Username: %s\n", users[index].username);

    if (users[index].locked)
        printf("Status: LOCKED\n");
    else
        printf("Status: ACTIVE\n");

    printf("Failed attempts: %d/%d\n",
           users[index].failedAttempts, MAX_ATTEMPTS);
}

void adminReport(void)
{
    char password[30];

    printf("\n========== ADMIN LOGIN ==========\n");

    printf("Enter admin password: ");
    readLine(password, sizeof(password));

    if (strcmp(password, "admin123") != 0)
    {
        printf("Access denied!\n");
        return;
    }

    printf("\n========== ADMIN REPORT ==========\n");

    printf("Total registered users: %d\n", userCount);

    int active = 0;
    int locked = 0;

    for (int i = 0; i < userCount; i++)
    {
        if (users[i].locked)
            locked++;
        else
            active++;
    }

    printf("Active accounts: %d\n", active);
    printf("Locked accounts: %d\n", locked);

    printf("\n---------- USER DETAILS ----------\n");

    for (int i = 0; i < userCount; i++)
    {
        printf("Username: %s | ", users[i].username);

        if (users[i].locked)
            printf("Status: LOCKED\n");
        else
            printf("Status: ACTIVE\n");
    }

    printf("\nLogin history is available in login_history.txt\n");
}