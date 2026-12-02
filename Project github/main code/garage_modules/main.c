#include <stdio.h>
#include <string.h>
#include "user.h"
#include "job.h"
#include "utils.h"
#include "dashboard.h"

// Main
int main(void) {
    struct User loggedUser;
    int choice;

    loadJobs();

    while (1) {
        printf("\n================================\n");
        printf(" GARAGE SERVICE MANAGEMENT SYSTEM\n");
        printf("================================\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Forgot Password\n");
        printf("4. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid choice!\n");
            continue;
        }

        while (getchar() != '\n');

        if (choice == 1) {
            registerUser();
            pauseProgram();
        }
        else if (choice == 2) {
            if (loginUser(&loggedUser)) {

                if (strcmp(loggedUser.role, "Admin") == 0)
                    adminDashboard(&loggedUser);

                else if (strcmp(loggedUser.role, "Staff") == 0)
                    staffDashboard(&loggedUser);

                else if (strcmp(loggedUser.role, "Customer") == 0)
                    customerDashboard(&loggedUser);
            }

            pauseProgram();
        }
        else if (choice == 3) {
            forgotPassword();
            pauseProgram();
        }
        else if (choice == 4) {
            printf("Thank you for using the system!\n");
            break;
        }
        else {
            printf("Invalid choice!\n");
            pauseProgram();
        }
    }

    return 0;
}
