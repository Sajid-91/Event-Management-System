#ifndef EVENT_MANAGER_H
#define EVENT_MANAGER_H

#include "Database.h"
#include <string>

class EventManager {
private:
    Database& db;

    static bool isValidEventDate(const std::string& eventDate);

public:
    EventManager(Database& database);

    // Event Creation
    bool createEvent(
        const std::string& title,
        const std::string& description,
        const std::string& eventDate,
        const std::string& venue,
        int organizerId
    );

    // Event Viewing
    bool viewEvent(int eventId);

    // Event Listing
    bool listAllEvents();

    // Event Updating
    bool updateEvent(
        int eventId,
        const std::string& title,
        const std::string& description,
        const std::string& eventDate,
        const std::string& venue,
        int organizerId
    );

    // Event Deletion
    bool deleteEvent(int eventId, int organizerId);
};

#endif
