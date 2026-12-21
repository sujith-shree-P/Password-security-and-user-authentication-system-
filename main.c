#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "security.h"

User users[MAX_USERS];
int userCount = 0;

void readLine(char str[], int size)
{
    if (fgets(str, size, stdin) != NULL)
    {
        str[strcspn(str, "\n")] = '\0';
    }
}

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