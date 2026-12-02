#include <stdio.h>
#include <string.h>
#include "user.h"
#include "utils.h"

// Check email existence
int emailExists(char email[]) {
    FILE *fp;
    struct User u;

    fp = fopen("users.csv", "r");

    if (fp == NULL)
        return 0;

    while (fscanf(fp,
        "%99[^,],%49[^,],%lu,%19[^,],%99[^,],%lu\n",
        u.email, u.name, &u.passwordHash, u.role,
        u.securityQuestion, &u.securityAnswerHash) == 6) {

        if (strcmp(u.email, email) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// Save a user
void saveUser(struct User u) {
    FILE *fp = fopen("users.csv", "a");

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    fprintf(fp, "%s,%s,%lu,%s,%s,%lu\n",
            u.email, u.name, u.passwordHash,
            u.role, u.securityQuestion,
            u.securityAnswerHash);

    fclose(fp);
}

// Registration
void registerUser(void) {
    struct User u;
    char password[50], answer[100];
    int choice;

    printf("\n===== REGISTRATION =====\n");

    printf("Full Name: ");
    inputText(u.name, sizeof(u.name));

    if (u.name[0] == '\0' || strchr(u.name, ',')) {
        printf("Invalid name!\n");
        return;
    }

    printf("Email: ");
    inputText(u.email, sizeof(u.email));

    if (!validEmail(u.email)) {
        printf("Invalid email format!\n");
        return;
    }

    if (emailExists(u.email)) {
        printf("Email already registered!\n");
        return;
    }

    // Password criteria
    while (1) {
        showPasswordRules();
        getPassword(password);

        if (validPassword(password)) {
            printf("Password accepted!\n");
            break;
        }

        printf("\nWeak password! Try again.\n");
    }

    u.passwordHash = hashPassword(password);

    // Role selection (Admin removed)
    printf("\nSelect Role:\n");
    printf("1. Mechanic (Service Staff)\n");
    printf("2. Customer\n");
    printf("Choice: ");

    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n');
        printf("Invalid choice!\n");
        return;
    }

    while (getchar() != '\n');

    if (choice == 1)
        strcpy(u.role, "Staff");
    else if (choice == 2)
        strcpy(u.role, "Customer");
    else {
        printf("Invalid role!\n");
        return;
    }

    // Security question
    printf("\nSelect Security Question:\n");
    printf("1. What is your childhood nickname?\n");
    printf("2. What is the name of your first school?\n");
    printf("3. What is your favorite color?\n");
    printf("4. What is your favorite food?\n");
    printf("Choice: ");

    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n');
        printf("Invalid choice!\n");
        return;
    }

    while (getchar() != '\n');

    switch (choice) {
        case 1:
            strcpy(u.securityQuestion,
                   "What is your childhood nickname?");
            break;

        case 2:
            strcpy(u.securityQuestion,
                   "What is the name of your first school?");
            break;

        case 3:
            strcpy(u.securityQuestion,
                   "What is your favorite color?");
            break;

        case 4:
            strcpy(u.securityQuestion,
                   "What is your favorite food?");
            break;

        default:
            printf("Invalid choice!\n");
            return;
    }

    printf("Security Answer: ");
    inputText(answer, sizeof(answer));

    if (answer[0] == '\0' || strchr(answer, ',')) {
        printf("Invalid answer!\n");
        return;
    }

    u.securityAnswerHash = hashPassword(answer);

    saveUser(u);

    printf("\nRegistration successful!\n");
}

// Login
int loginUser(struct User *loggedUser) {
    FILE *fp;
    struct User u;
    char email[100], password[50];

    printf("\n===== LOGIN =====\n");

    printf("Email: ");
    inputText(email, sizeof(email));

    if (!validEmail(email)) {
        printf("Invalid email!\n");
        return 0;
    }

    getPassword(password);

    fp = fopen("users.csv", "r");

    if (fp == NULL) {
        printf("No registered accounts found.\n");
        return 0;
    }

    while (fscanf(fp,
        "%99[^,],%49[^,],%lu,%19[^,],%99[^,],%lu\n",
        u.email, u.name, &u.passwordHash, u.role,
        u.securityQuestion, &u.securityAnswerHash) == 6) {

        if (strcmp(u.email, email) == 0 &&
            u.passwordHash == hashPassword(password)) {

            *loggedUser = u;
            fclose(fp);

            printf("Login successful!\n");
            return 1;
        }
    }

    fclose(fp);

    printf("Wrong email or password!\n");
    return 0;
}

// Save updated user list
void saveAllUsers(struct User users[], int count) {
    FILE *fp;
    int i;

    fp = fopen("users.csv", "w");

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(fp, "%s,%s,%lu,%s,%s,%lu\n",
                users[i].email, users[i].name,
                users[i].passwordHash, users[i].role,
                users[i].securityQuestion,
                users[i].securityAnswerHash);
    }

    fclose(fp);
}

// Password reset while logged in
void resetPassword(struct User *loggedUser) {
    FILE *fp;
    struct User users[MAX_USERS];
    char oldPass[50], newPass[50];
    int count = 0, i, found = 0;

    printf("\nEnter old password:\n");
    getPassword(oldPass);

    if (hashPassword(oldPass) != loggedUser->passwordHash) {
        printf("Wrong old password!\n");
        return;
    }

    while (1) {
        showPasswordRules();
        printf("Enter new password:\n");
        getPassword(newPass);

        if (validPassword(newPass)) {
            printf("Password accepted!\n");
            break;
        }

        printf("\nWeak password! Try again.\n");
    }

    fp = fopen("users.csv", "r");

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    while (count < MAX_USERS &&
        fscanf(fp,
        "%99[^,],%49[^,],%lu,%19[^,],%99[^,],%lu\n",
        users[count].email, users[count].name,
        &users[count].passwordHash, users[count].role,
        users[count].securityQuestion,
        &users[count].securityAnswerHash) == 6) {

        if (strcmp(users[count].email, loggedUser->email) == 0) {
            users[count].passwordHash = hashPassword(newPass);
            loggedUser->passwordHash = hashPassword(newPass);
            found = 1;
        }

        count++;
    }

    fclose(fp);

    if (!found) {
        printf("Account not found!\n");
        return;
    }

    saveAllUsers(users, count);

    printf("Password changed successfully!\n");
}

// Forgot password using security question
void forgotPassword(void) {
    FILE *fp;
    struct User users[MAX_USERS];
    char email[100], answer[100], newPass[50];
    int count = 0, i, found = -1;

    printf("\n===== FORGOT PASSWORD =====\n");
    printf("Registered Email: ");
    inputText(email, sizeof(email));

    if (!validEmail(email)) {
        printf("Invalid email!\n");
        return;
    }

    fp = fopen("users.csv", "r");

    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    while (count < MAX_USERS &&
        fscanf(fp,
        "%99[^,],%49[^,],%lu,%19[^,],%99[^,],%lu\n",
        users[count].email, users[count].name,
        &users[count].passwordHash, users[count].role,
        users[count].securityQuestion,
        &users[count].securityAnswerHash) == 6) {

        if (strcmp(users[count].email, email) == 0)
            found = count;

        count++;
    }

    fclose(fp);

    if (found == -1) {
        printf("Email not found!\n");
        return;
    }

    printf("\nSecurity Question:\n%s\n",
           users[found].securityQuestion);

    printf("Answer: ");
    inputText(answer, sizeof(answer));

    if (hashPassword(answer) !=
        users[found].securityAnswerHash) {

        printf("Incorrect security answer!\n");
        return;
    }

    printf("\nSecurity answer verified!\n");

    while (1) {
        showPasswordRules();
        printf("Enter new password:\n");
        getPassword(newPass);

        if (validPassword(newPass)) {
            printf("Password accepted!\n");
            break;
        }

        printf("\nWeak password! Try again.\n");
    }

    users[found].passwordHash = hashPassword(newPass);

    saveAllUsers(users, count);

    printf("Password reset successful!\n");
}
