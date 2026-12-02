#ifndef DASHBOARD_H
#define DASHBOARD_H

#include "user.h"

void customerDashboard(struct User *loggedUser);
void adminDashboard(struct User *loggedUser);
void staffDashboard(struct User *loggedUser);

#endif
