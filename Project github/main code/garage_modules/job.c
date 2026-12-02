#include <stdio.h>
#include <string.h>
#include "job.h"
#include "utils.h"

struct Job jobs[MAX_JOBS];
int jobCount = 0;

// Load jobs
void loadJobs(void) {
    FILE *fp;
    struct Job j;

    fp = fopen("jobs.csv", "r");
    jobCount = 0;

    if (fp == NULL)
        return;

    while (jobCount < MAX_JOBS &&
        fscanf(fp, "%d,%49[^,],%29[^,],%49[^,],%f,%19[^\n]\n",
        &j.id, j.customer, j.vehicle,
        j.service, &j.cost, j.status) == 6) {

        jobs[jobCount++] = j;
    }

    fclose(fp);
}

// Save jobs
void saveJobs(void) {
    FILE *fp;
    int i;

    fp = fopen("jobs.csv", "w");

    if (fp == NULL) {
        printf("Could not save jobs!\n");
        return;
    }

    for (i = 0; i < jobCount; i++) {
        fprintf(fp, "%d,%s,%s,%s,%.2f,%s\n",
                jobs[i].id, jobs[i].customer,
                jobs[i].vehicle, jobs[i].service,
                jobs[i].cost, jobs[i].status);
    }

    fclose(fp);
}

// Find job
int findJob(int id) {
    int i;

    for (i = 0; i < jobCount; i++) {
        if (jobs[i].id == id)
            return i;
    }

    return -1;
}

// Add job
void addJob(void) {
    struct Job j;

    if (jobCount >= MAX_JOBS) {
        printf("Job limit reached!\n");
        return;
    }

    printf("\n===== ADD SERVICE JOB =====\n");
    printf("Job ID (0 to cancel): ");

    if (scanf("%d", &j.id) != 1) {
        while (getchar() != '\n');
        printf("Invalid ID!\n");
        return;
    }

    while (getchar() != '\n');

    if (j.id == 0) {
        printf("Cancelled.\n");
        return;
    }

    if (findJob(j.id) != -1) {
        printf("Job ID already exists!\n");
        return;
    }

    printf("Customer Name: ");
    inputText(j.customer, sizeof(j.customer));

    printf("Vehicle Number: ");
    inputText(j.vehicle, sizeof(j.vehicle));

    printf("Service Type: ");
    inputText(j.service, sizeof(j.service));

    if (strchr(j.customer, ',') ||
        strchr(j.vehicle, ',') ||
        strchr(j.service, ',')) {

        printf("Commas are not allowed!\n");
        return;
    }

    printf("Service Cost: ");

    if (scanf("%f", &j.cost) != 1 || j.cost < 0) {
        while (getchar() != '\n');
        printf("Invalid cost!\n");
        return;
    }

    while (getchar() != '\n');

    strcpy(j.status, "Pending");

    jobs[jobCount++] = j;

    saveJobs();

    printf("Job added successfully!\n");
}

// View all jobs
void viewJobs(void) {
    int i;
    float total = 0;

    printf("\n========== ALL JOBS ==========\n");

    if (jobCount == 0) {
        printf("No jobs available.\n");
        return;
    }

    printf("%-5s %-15s %-15s %-18s %-10s %-15s\n",
           "ID", "Customer", "Vehicle",
           "Service", "Cost", "Status");

    for (i = 0; i < jobCount; i++) {
        printf("%-5d %-15s %-15s %-18s %-10.2f %-15s\n",
               jobs[i].id, jobs[i].customer,
               jobs[i].vehicle, jobs[i].service,
               jobs[i].cost, jobs[i].status);

        total += jobs[i].cost;
    }

    printf("\nTotal Service Value: %.2f BDT\n", total);
}

// Search vehicle
void searchVehicle(void) {
    char vehicle[30];
    int i, found = 0;

    printf("Vehicle Number: ");
    inputText(vehicle, sizeof(vehicle));

    for (i = 0; i < jobCount; i++) {
        if (strcmp(jobs[i].vehicle, vehicle) == 0) {
            printf("\nJob ID: %d\n", jobs[i].id);
            printf("Customer: %s\n", jobs[i].customer);
            printf("Vehicle: %s\n", jobs[i].vehicle);
            printf("Service: %s\n", jobs[i].service);
            printf("Cost: %.2f\n", jobs[i].cost);
            printf("Status: %s\n", jobs[i].status);

            found = 1;
        }
    }

    if (!found)
        printf("No job found for this vehicle!\n");
}

// Update job details
void updateJob(void) {
    int id, index, choice;

    printf("Job ID (0 to cancel): ");

    if (scanf("%d", &id) != 1) {
        while (getchar() != '\n');
        printf("Invalid ID!\n");
        return;
    }

    while (getchar() != '\n');

    if (id == 0)
        return;

    index = findJob(id);

    if (index == -1) {
        printf("Job not found!\n");
        return;
    }

    printf("\n1. Customer Name\n");
    printf("2. Service Type\n");
    printf("3. Cost\n");
    printf("Choice: ");

    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n');
        printf("Invalid choice!\n");
        return;
    }

    while (getchar() != '\n');

    if (choice == 1) {
        printf("New Customer Name: ");
        inputText(jobs[index].customer,
                  sizeof(jobs[index].customer));

        if (strchr(jobs[index].customer, ',')) {
            printf("Comma not allowed!\n");
            return;
        }
    }
    else if (choice == 2) {
        printf("New Service Type: ");
        inputText(jobs[index].service,
                  sizeof(jobs[index].service));

        if (strchr(jobs[index].service, ',')) {
            printf("Comma not allowed!\n");
            return;
        }
    }
    else if (choice == 3) {
        printf("New Cost: ");

        if (scanf("%f", &jobs[index].cost) != 1 ||
            jobs[index].cost < 0) {

            while (getchar() != '\n');
            printf("Invalid cost!\n");
            return;
        }

        while (getchar() != '\n');
    }
    else {
        printf("Invalid choice!\n");
        return;
    }

    saveJobs();

    printf("Job updated successfully!\n");
}

// Delete job
void deleteJob(void) {
    int id, index, i;

    printf("Job ID (0 to cancel): ");

    if (scanf("%d", &id) != 1) {
        while (getchar() != '\n');
        printf("Invalid ID!\n");
        return;
    }

    while (getchar() != '\n');

    if (id == 0)
        return;

    index = findJob(id);

    if (index == -1) {
        printf("Job not found!\n");
        return;
    }

    for (i = index; i < jobCount - 1; i++)
        jobs[i] = jobs[i + 1];

    jobCount--;

    saveJobs();

    printf("Job deleted successfully!\n");
}

// Update job status
void updateStatus(void) {
    int id, index, choice;

    printf("Job ID: ");

    if (scanf("%d", &id) != 1) {
        while (getchar() != '\n');
        printf("Invalid ID!\n");
        return;
    }

    while (getchar() != '\n');

    index = findJob(id);

    if (index == -1) {
        printf("Job not found!\n");
        return;
    }

    printf("\n1. Pending\n");
    printf("2. In Progress\n");
    printf("3. Completed\n");
    printf("Choice: ");

    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n');
        printf("Invalid choice!\n");
        return;
    }

    while (getchar() != '\n');

    if (choice == 1)
        strcpy(jobs[index].status, "Pending");
    else if (choice == 2)
        strcpy(jobs[index].status, "InProgress");
    else if (choice == 3)
        strcpy(jobs[index].status, "Completed");
    else {
        printf("Invalid choice!\n");
        return;
    }

    saveJobs();

    printf("Status updated successfully!\n");
}

// Generate bill
void generateBill(void) {
    int id, index;
    FILE *fp;

    printf("Job ID: ");

    if (scanf("%d", &id) != 1) {
        while (getchar() != '\n');
        printf("Invalid ID!\n");
        return;
    }

    while (getchar() != '\n');

    index = findJob(id);

    if (index == -1) {
        printf("Job not found!\n");
        return;
    }

    printf("\n========== GARAGE BILL ==========\n");
    printf("Job ID: %d\n", jobs[index].id);
    printf("Customer: %s\n", jobs[index].customer);
    printf("Vehicle: %s\n", jobs[index].vehicle);
    printf("Service: %s\n", jobs[index].service);
    printf("Status: %s\n", jobs[index].status);
    printf("--------------------------------\n");
    printf("Total: %.2f BDT\n", jobs[index].cost);
    printf("================================\n");

    fp = fopen("bills.csv", "a");

    if (fp != NULL) {
        fprintf(fp, "%d,%s,%s,%s,%.2f\n",
                jobs[index].id, jobs[index].customer,
                jobs[index].vehicle, jobs[index].service,
                jobs[index].cost);

        fclose(fp);
        printf("Bill record saved.\n");
    }
    else {
        printf("Could not save bill record.\n");
    }
}
