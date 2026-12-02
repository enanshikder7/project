#ifndef USER_H
#define USER_H

#define MAX_USERS 100

// User information
struct User {
    char email[100];
    char name[50];
    unsigned long passwordHash;
    char role[20];
    char securityQuestion[100];
    unsigned long securityAnswerHash;
};

int emailExists(char email[]);
void saveUser(struct User u);
void registerUser(void);
int loginUser(struct User *loggedUser);
void saveAllUsers(struct User users[], int count);
void resetPassword(struct User *loggedUser);
void forgotPassword(void);

#endif
