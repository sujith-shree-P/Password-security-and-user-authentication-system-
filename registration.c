#include <stdio.h>
#include <string.h>
#include "security.h"

int findUserRecursive(const char username[], int index)
{
    if (index >= userCount)
        return -1;

    if (strcmp(users[index].username, username) == 0)
        return index;

    return findUserRecursive(username, index + 1);
}

int findUser(const char username[])
{
    return findUserRecursive(username, 0);
}

void registerUser(void)
{
    char username[30];
    char password[50];

    if (userCount >= MAX_USERS)
    {
        printf("User limit reached!\n");
        return;
    }

    printf("\nEnter username: ");
    readLine(username, sizeof(username));

    if (strlen(username) == 0)
    {
        printf("Username cannot be empty!\n");
        return;
    }

    if (findUser(username) != -1)
    {
        printf("Username already exists!\n");
        return;
    }

    printf("Enter password: ");
    readLine(password, sizeof(password));

    if (strlen(password) < 6)
    {
        printf("Password must contain at least 6 characters.\n");
        return;
    }

    strcpy(users[userCount].username, username);

    users[userCount].salt = 1000 + userCount * 137;
    users[userCount].password[0] = '\0';

    unsigned long hashed =
        hashPassword(password, users[userCount].salt);

    snprintf(users[userCount].password,
             sizeof(users[userCount].password),
             "%lu", hashed);

    users[userCount].failedAttempts = 0;
    users[userCount].locked = 0;

    userCount++;

    saveUsers();

    printf("\nRegistration successful!\n");
    printf("Password strength: ");

    int strength = checkPasswordStrength(password);

    if (strength == 3)
        printf("Strong\n");
    else if (strength == 2)
        printf("Medium\n");
    else
        printf("Weak\n");
}

void saveUsers(void)
{
    FILE *fp = fopen("users.txt", "w");

    if (fp == NULL)
    {
        printf("Unable to save user records.\n");
        return;
    }

    for (int i = 0; i < userCount; i++)
    {
        fprintf(fp, "%s %s %lu %d %d\n",
                users[i].username,
                users[i].password,
                users[i].salt,
                users[i].failedAttempts,
                users[i].locked);
    }

    fclose(fp);
}

void loadUsers(void)
{
    FILE *fp = fopen("users.txt", "r");

    if (fp == NULL)
        return;

    userCount = 0;

    while (userCount < MAX_USERS &&
           fscanf(fp, "%29s %49s %lu %d %d",
                  users[userCount].username,
                  users[userCount].password,
                  &users[userCount].salt,
                  &users[userCount].failedAttempts,
                  &users[userCount].locked) == 5)
    {
        userCount++;
    }

    fclose(fp);
}