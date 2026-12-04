
#ifndef REGISTRATION_MANAGER_H
#define REGISTRATION_MANAGER_H

#include "Database.h"

class RegistrationManager {
private:
    Database& db;

public:
    RegistrationManager(Database& database);

    // Event Registration
    bool registerForEvent(int userId, int eventId);
bool cancelRegistration(int userId, int eventId);
void viewParticipants(int eventId);
};

#endif
