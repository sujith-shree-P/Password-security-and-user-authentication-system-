#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_USERS 50
#define MAX_ATTEMPTS 3

typedef struct
{
    char username[30];
    char password[50];
    unsigned long salt;
    int failedAttempts;
    int locked;
} User;

User users[MAX_USERS];
int userCount = 0;

/* Function Declarations */

void readLine(char str[], int size);
int findUserRecursive(const char username[], int index);
int findUser(const char username[]);

void registerUser(void);
void saveUsers(void);
void loadUsers(void);

void validateLogin(void);
void logAttempt(const char username[], const char result[]);

int checkPasswordStrength(const char password[]);
unsigned long hashPassword(const char password[], unsigned long salt);
void lockAccount(int index);
void testStrength(void);

void viewHistory(void);
void accountStatus(void);
void adminReport(void);


/* Read String Input */

void readLine(char str[], int size)
{
    if (fgets(str, size, stdin) != NULL)
    {
        str[strcspn(str, "\n")] = '\0';
    }
}


/* Recursive User Search */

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


/* User Registration */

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


/* Save User Records */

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


/* Load User Records */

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


/* Login History Logging */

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


/* User Login Validation */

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


/* Password Strength Checker */

int checkPasswordStrength(const char password[])
{
    int upper = 0;
    int lower = 0;
    int digit = 0;
    int special = 0;

    for (int i = 0; password[i] != '\0'; i++)
    {
        if (isupper((unsigned char)password[i]))
            upper++;

        else if (islower((unsigned char)password[i]))
            lower++;

        else if (isdigit((unsigned char)password[i]))
            digit++;

        else
            special++;
    }

    if (strlen(password) >= 8 &&
        upper && lower && digit && special)
        return 3;

    if (strlen(password) >= 6 &&
        (upper || lower) && digit)
        return 2;

    return 1;
}


/* Educational Demonstration Hash Function */

unsigned long hashPassword(const char password[],
                           unsigned long salt)
{
    unsigned long hash = 5381;

    hash = hash * 33 + salt;

    for (int i = 0; password[i] != '\0'; i++)
    {
        hash = ((hash << 5) + hash) +
               (unsigned char)password[i];
    }

    return hash;
}


/* Account Locking */

void lockAccount(int index)
{
    users[index].locked = 1;

    printf("\nWARNING: Maximum login attempts reached!\n");
    printf("Your account has been locked.\n");

    saveUsers();
}


/* Password Strength Testing */

void testStrength(void)
{
    char password[50];

    printf("\nEnter password to check: ");
    readLine(password, sizeof(password));

    int strength = checkPasswordStrength(password);

    if (strength == 3)
        printf("Password Strength: STRONG\n");

    else if (strength == 2)
        printf("Password Strength: MEDIUM\n");

    else
        printf("Password Strength: WEAK\n");

    printf("\nPassword tips:\n");
    printf("- Use at least 8 characters.\n");
    printf("- Include uppercase and lowercase letters.\n");
    printf("- Include numbers.\n");
    printf("- Include special characters.\n");
}


/* View Login History */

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


/* Account Status */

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


/* Admin Login Report */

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


/* Main Function */

int main(void)
{
    int choice;

    srand((unsigned int)time(NULL));
    loadUsers();

    do
    {
        printf("\n====================================\n");
        printf("       SECUREGATE SYSTEM\n");
        printf(" Password Security & Authentication\n");
        printf("====================================\n");

        printf("1. User Registration\n");
        printf("2. User Login\n");
        printf("3. Check Password Strength\n");
        printf("4. View Login History\n");
        printf("5. Account Status\n");
        printf("6. Admin Login Report\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        while (getchar() != '\n');

        switch (choice)
        {
            case 1:
                registerUser();
                break;

            case 2:
                validateLogin();
                break;

            case 3:
                testStrength();
                break;

            case 4:
                viewHistory();
                break;

            case 5:
                accountStatus();
                break;

            case 6:
                adminReport();
                break;

            case 7:
                saveUsers();
                printf("Thank you for using SECUREGATE!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 7);

    return 0;
}