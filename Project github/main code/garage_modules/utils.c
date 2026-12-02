#include <stdio.h>
#include <string.h>
#include <conio.h>
#include "utils.h"

// Hash function
unsigned long hashPassword(char password[]) {
    unsigned long hash = 5381;
    int i;

    for (i = 0; password[i] != '\0'; i++)
        hash = hash * 33 + (unsigned char)password[i];

    return hash;
}

// Password validation
int validPassword(char password[]) {
    int i;
    int upper = 0, lower = 0, digit = 0, special = 0;

    for (i = 0; password[i] != '\0'; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z')
            upper = 1;
        else if (password[i] >= 'a' && password[i] <= 'z')
            lower = 1;
        else if (password[i] >= '0' && password[i] <= '9')
            digit = 1;
        else
            special = 1;
    }

    return strlen(password) >= 8 &&
           upper && lower && digit && special;
}

// Password rules
void showPasswordRules(void) {
    printf("\nPassword must contain:\n");
    printf("- At least 8 characters\n");
    printf("- 1 uppercase letter\n");
    printf("- 1 lowercase letter\n");
    printf("- 1 number\n");
    printf("- 1 special character\n");
}

// Text input
void inputText(char text[], int size) {
    if (fgets(text, size, stdin) != NULL)
        text[strcspn(text, "\n")] = '\0';
    else
        text[0] = '\0';
}

// Email validation
int validEmail(char email[]) {
    char *at, *dot;

    if (strchr(email, ',') || strchr(email, ' '))
        return 0;

    at = strchr(email, '@');

    if (at == NULL || at == email || strchr(at + 1, '@'))
        return 0;

    dot = strrchr(at + 1, '.');

    if (dot == NULL || dot == at + 1 || dot[1] == '\0')
        return 0;

    if (dot - (at + 1) < 1)
        return 0;

    if (strlen(dot + 1) < 2)
        return 0;

    return 1;
}

// Password input with show/hide
void getPassword(char password[]) {
    int show, i = 0;
    int ch;

    printf("Show password? (1=Yes, 0=No): ");

    if (scanf("%d", &show) != 1) {
        while (getchar() != '\n');
        show = 0;
    }

    while (getchar() != '\n');

    printf("Password: ");

    while (1) {
        ch = getch();

        if (ch == 13)
            break;

        if (ch == 8) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        }
        else if (ch != 0 && ch != 224 && i < 49) {
            password[i++] = ch;

            if (show == 1)
                printf("%c", ch);
            else
                printf("*");
        }
    }

    password[i] = '\0';
    printf("\n");
}

// Wait for Enter
void pauseProgram(void) {
    printf("\nPress Enter to continue...");
    getchar();
}
