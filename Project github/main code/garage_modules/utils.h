#ifndef UTILS_H
#define UTILS_H

unsigned long hashPassword(char password[]);
int validPassword(char password[]);
void showPasswordRules(void);
void inputText(char text[], int size);
int validEmail(char email[]);
void getPassword(char password[]);
void pauseProgram(void);

#endif
