#ifndef JOB_H
#define JOB_H

#define MAX_JOBS 100

// Service job information
struct Job {
    int id;
    char customer[50];
    char vehicle[30];
    char service[50];
    float cost;
    char status[20];
};

extern struct Job jobs[MAX_JOBS];
extern int jobCount;

void loadJobs(void);
void saveJobs(void);
int findJob(int id);
void addJob(void);
void viewJobs(void);
void searchVehicle(void);
void updateJob(void);
void deleteJob(void);
void updateStatus(void);
void generateBill(void);

#endif
