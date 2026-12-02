#include <stdio.h>
#include <string.h>
#include "dashboard.h"
#include "user.h"
#include "job.h"
#include "utils.h"

// Customer: view own jobs by name
void customerDashboard(struct User *loggedUser) {
    int i, found = 0;

    while (1) {
        printf("\n====== CUSTOMER DASHBOARD ======\n");
        printf("1. View My Service Jobs\n");
        printf("2. Search My Vehicle\n");
        printf("3. Reset Password\n");
        printf("4. Logout\n");
        printf("Choice: ");

        int choice;

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid choice!\n");
            continue;
        }

        while (getchar() != '\n');

        switch (choice) {
            case 1:
                found = 0;

                printf("\n===== MY SERVICE JOBS =====\n");

                for (i = 0; i < jobCount; i++) {
                    if (strcmp(jobs[i].customer,
                               loggedUser->name) == 0) {

                        printf("\nJob ID: %d\n", jobs[i].id);
                        printf("Vehicle: %s\n", jobs[i].vehicle);
                        printf("Service: %s\n", jobs[i].service);
                        printf("Cost: %.2f BDT\n", jobs[i].cost);
                        printf("Status: %s\n", jobs[i].status);

                        found = 1;
                    }
                }

                if (!found)
                    printf("No service jobs found for your name.\n");

                break;

            case 2: {
                char vehicle[30];

                printf("Vehicle Number: ");
                inputText(vehicle, sizeof(vehicle));

                found = 0;

                for (i = 0; i < jobCount; i++) {
                    if (strcmp(jobs[i].customer,
                               loggedUser->name) == 0 &&
                        strcmp(jobs[i].vehicle, vehicle) == 0) {

                        printf("\nJob ID: %d\n", jobs[i].id);
                        printf("Service: %s\n", jobs[i].service);
                        printf("Cost: %.2f BDT\n", jobs[i].cost);
                        printf("Status: %s\n", jobs[i].status);

                        found = 1;
                    }
                }

                if (!found)
                    printf("No matching vehicle/job found.\n");

                break;
            }

            case 3:
                resetPassword(loggedUser);
                break;

            case 4:
                return;

            default:
                printf("Invalid choice!\n");
        }

        pauseProgram();
    }
}

// Admin dashboard
void adminDashboard(struct User *loggedUser) {
    int choice;

    while (1) {
        printf("\n====== ADMIN DASHBOARD ======\n");
        printf("1. Add Service Job\n");
        printf("2. View All Jobs\n");
        printf("3. Update Job Details\n");
        printf("4. Delete Job\n");
        printf("5. Search Vehicle\n");
        printf("6. Generate Bill\n");
        printf("7. Update Job Status\n");
        printf("8. Reset Password\n");
        printf("9. Logout\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid choice!\n");
            continue;
        }

        while (getchar() != '\n');

        switch (choice) {
            case 1: addJob(); break;
            case 2: viewJobs(); break;
            case 3: updateJob(); break;
            case 4: deleteJob(); break;
            case 5: searchVehicle(); break;
            case 6: generateBill(); break;
            case 7: updateStatus(); break;
            case 8: resetPassword(loggedUser); break;
            case 9: return;
            default: printf("Invalid choice!\n");
        }

        pauseProgram();
    }
}

// Mechanic dashboard
void staffDashboard(struct User *loggedUser) {
    int choice;

    while (1) {
        printf("\n====== MECHANIC DASHBOARD ======\n");
        printf("1. View All Jobs\n");
        printf("2. Search Vehicle\n");
        printf("3. Update Job Status\n");
        printf("4. Reset Password\n");
        printf("5. Logout\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid choice!\n");
            continue;
        }

        while (getchar() != '\n');

        switch (choice) {
            case 1: viewJobs(); break;
            case 2: searchVehicle(); break;
            case 3: updateStatus(); break;
            case 4: resetPassword(loggedUser); break;
            case 5: return;
            default: printf("Invalid choice!\n");
        }

        pauseProgram();
    }
}
