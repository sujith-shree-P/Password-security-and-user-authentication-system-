#ifndef SECURITY_H
#define SECURITY_H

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

extern User users[MAX_USERS];
extern int userCount;

void readLine(char str[], int size);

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

#endif