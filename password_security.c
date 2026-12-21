#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "security.h"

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

/* Educational demonstration hash only.
   Not suitable for real-world password storage. */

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

void lockAccount(int index)
{
    users[index].locked = 1;

    printf("\nWARNING: Maximum login attempts reached!\n");
    printf("Your account has been locked.\n");

    saveUsers();
}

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