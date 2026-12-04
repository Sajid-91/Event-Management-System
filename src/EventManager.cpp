
#include "EventManager.h"

#include <mysql.h>
#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;

EventManager::EventManager(Database& database)
    : db(database) {
}

// Validate YYYY-MM-DD HH:MM:SS
bool EventManager::isValidEventDate(const string& eventDate) {

    if (eventDate.length() != 19) {
        return false;
    }

    if (eventDate[4] != '-' ||
        eventDate[7] != '-' ||
        eventDate[10] != ' ' ||
        eventDate[13] != ':' ||
        eventDate[16] != ':') {
        return false;
    }

    for (int i = 0; i < 19; i++) {
        if (i == 4 || i == 7 || i == 10 ||
            i == 13 || i == 16) {
            continue;
        }

        if (!isdigit(static_cast<unsigned char>(eventDate[i]))) {
            return false;
        }
    }

    int year = stoi(eventDate.substr(0, 4));
    int month = stoi(eventDate.substr(5, 2));
    int day = stoi(eventDate.substr(8, 2));

    int hour = stoi(eventDate.substr(11, 2));
    int minute = stoi(eventDate.substr(14, 2));
    int second = stoi(eventDate.substr(17, 2));

    if (year < 1000 || year > 9999 ||
        month < 1 || month > 12 ||
        hour < 0 || hour > 23 ||
        minute < 0 || minute > 59 ||
        second < 0 || second > 59) {
        return false;
    }

    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    bool leapYear =
        (year % 400 == 0) ||
        (year % 4 == 0 && year % 100 != 0);

    if (leapYear) {
        daysInMonth[1] = 29;
    }

    if (day < 1 || day > daysInMonth[month - 1]) {
        return false;
    }

    return true;
}

// ==========================================
// EVENT CREATION
// ==========================================

bool EventManager::createEvent(
    const string& title,
    const string& description,
    const string& eventDate,
    const string& venue,
    int organizerId
) {

    // Check database connection
    if (!db.isConnected()) {
        cout << "Database is not connected!" << endl;
        return false;
    }

    // Validate event title
    if (title.empty() || title.length() > 150) {
        cout << "Invalid event title!" << endl;
        return false;
    }

    // Reject titles containing only whitespace
    bool validTitle = false;

    for (unsigned char ch : title) {
        if (!isspace(ch)) {
            validTitle = true;
        }

        if (iscntrl(ch)) {
            cout << "Invalid event title!" << endl;
            return false;
        }
    }

    if (!validTitle) {
        cout << "Event title cannot contain only spaces!" << endl;
        return false;
    }

    // Validate description length
    if (description.length() > 65535 ||
        description.find('\0') != string::npos) {
        cout << "Invalid event description!" << endl;
        return false;
    }

    // Validate event date
    if (!isValidEventDate(eventDate)) {
        cout << "Invalid event date or time!" << endl;
        return false;
    }

    // Validate venue
    if (venue.empty() || venue.length() > 150) {
        cout << "Invalid event venue!" << endl;
        return false;
    }

    bool validVenue = false;

    for (unsigned char ch : venue) {
        if (!isspace(ch)) {
            validVenue = true;
        }

        if (iscntrl(ch)) {
            cout << "Invalid event venue!" << endl;
            return false;
        }
    }

    if (!validVenue) {
        cout << "Event venue cannot contain only spaces!" << endl;
        return false;
    }

    // Validate organizer ID
    if (organizerId <= 0) {
        cout << "Invalid organizer ID!" << endl;
        return false;
    }

    // Initialize prepared statement
    MYSQL_STMT* statement = mysql_stmt_init(db.connection);

    if (statement == nullptr) {
        cerr << "Failed to initialize SQL statement!" << endl;
        return false;
    }

    // Only users with organizer role can create events
    const char* query =
        "INSERT INTO events "
        "(title, description, event_date, venue, organizer_id) "
        "SELECT ?, ?, ?, ?, user_id "
        "FROM users "
        "WHERE user_id = ? AND role = 'organizer'";

    if (mysql_stmt_prepare(
            statement,
            query,
            strlen(query)
        ) != 0) {

        cerr << "SQL preparation failed: "
             << mysql_stmt_error(statement) << endl;

        mysql_stmt_close(statement);
        return false;
    }

    // Prepare query parameters
    MYSQL_BIND parameters[5] = {};

    unsigned long titleLength = title.length();
    unsigned long descriptionLength = description.length();
    unsigned long dateLength = eventDate.length();
    unsigned long venueLength = venue.length();

    // Event title
    parameters[0].buffer_type = MYSQL_TYPE_STRING;
    parameters[0].buffer = (void*)title.c_str();
    parameters[0].buffer_length = titleLength;
    parameters[0].length = &titleLength;

    // Event description
    parameters[1].buffer_type = MYSQL_TYPE_STRING;
    parameters[1].buffer = (void*)description.c_str();
    parameters[1].buffer_length = descriptionLength;
    parameters[1].length = &descriptionLength;

    // Event date
    parameters[2].buffer_type = MYSQL_TYPE_STRING;
    parameters[2].buffer = (void*)eventDate.c_str();
    parameters[2].buffer_length = dateLength;
    parameters[2].length = &dateLength;

    // Event venue
    parameters[3].buffer_type = MYSQL_TYPE_STRING;
    parameters[3].buffer = (void*)venue.c_str();
    parameters[3].buffer_length = venueLength;
    parameters[3].length = &venueLength;

    // Organizer ID
    parameters[4].buffer_type = MYSQL_TYPE_LONG;
    parameters[4].buffer = &organizerId;

    // Bind parameters
    if (mysql_stmt_bind_param(statement, parameters) != 0) {

        cerr << "Parameter binding failed: "
             << mysql_stmt_error(statement) << endl;

        mysql_stmt_close(statement);
        return false;
    }

    // Execute query
    if (mysql_stmt_execute(statement) != 0) {

        cerr << "Event creation failed: "
             << mysql_stmt_error(statement) << endl;

        mysql_stmt_close(statement);
        return false;
    }

    // Check whether an event was actually inserted
    my_ulonglong affectedRows =
        mysql_stmt_affected_rows(statement);

    mysql_stmt_close(statement);

    if (affectedRows == 0) {
        cout << "Organizer not found or user is not an organizer!"
             << endl;
        return false;
    }

    cout << "Event created successfully!" << endl;

    return true;
}

// ==========================================
// VIEW ONE EVENT
// ==========================================

bool EventManager::viewEvent(int eventId) {

    if (!db.isConnected()) {
        cout << "Database is not connected!" << endl;
        return false;
    }

    if (eventId <= 0) {
        cout << "Invalid event ID!" << endl;
        return false;
    }

    MYSQL_STMT* statement = mysql_stmt_init(db.connection);

    if (statement == nullptr) {
        cerr << "Failed to initialize SQL statement!" << endl;
        return false;
    }

    const char* query =
        "SELECT e.event_id, e.title, e.description, "
        "e.event_date, e.venue, u.name "
        "FROM events e "
        "JOIN users u ON e.organizer_id = u.user_id "
        "WHERE e.event_id = ?";

    if (mysql_stmt_prepare(statement, query, strlen(query)) != 0) {
        cerr << "SQL preparation failed: "
             << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return false;
    }

    MYSQL_BIND parameter[1] = {};
    parameter[0].buffer_type = MYSQL_TYPE_LONG;
    parameter[0].buffer = &eventId;

    if (mysql_stmt_bind_param(statement, parameter) != 0) {
        cerr << "Parameter binding failed: "
             << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return false;
    }

    if (mysql_stmt_execute(statement) != 0) {
        cerr << "Event viewing failed: "
             << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return false;
    }

    if (mysql_stmt_store_result(statement) != 0) {
        cerr << "Failed to store event result: "
             << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return false;
    }

    if (mysql_stmt_num_rows(statement) == 0) {
        cout << "Event not found!" << endl;
        mysql_stmt_close(statement);
        return false;
    }

    int resultEventId = 0;

    char title[151] = {};
    char description[65536] = {};
    char eventDate[20] = {};
    char venue[151] = {};
    char organizerName[101] = {};

    unsigned long titleLength = 0;
    unsigned long descriptionLength = 0;
    unsigned long dateLength = 0;
    unsigned long venueLength = 0;
    unsigned long organizerLength = 0;

    my_bool descriptionIsNull = 0;

    MYSQL_BIND results[6] = {};

    results[0].buffer_type = MYSQL_TYPE_LONG;
    results[0].buffer = &resultEventId;

    results[1].buffer_type = MYSQL_TYPE_STRING;
    results[1].buffer = title;
    results[1].buffer_length = sizeof(title);
    results[1].length = &titleLength;

    results[2].buffer_type = MYSQL_TYPE_STRING;
    results[2].buffer = description;
    results[2].buffer_length = sizeof(description);
    results[2].length = &descriptionLength;
    results[2].is_null = &descriptionIsNull;

    results[3].buffer_type = MYSQL_TYPE_STRING;
    results[3].buffer = eventDate;
    results[3].buffer_length = sizeof(eventDate);
    results[3].length = &dateLength;

    results[4].buffer_type = MYSQL_TYPE_STRING;
    results[4].buffer = venue;
    results[4].buffer_length = sizeof(venue);
    results[4].length = &venueLength;

    results[5].buffer_type = MYSQL_TYPE_STRING;
    results[5].buffer = organizerName;
    results[5].buffer_length = sizeof(organizerName);
    results[5].length = &organizerLength;

    if (mysql_stmt_bind_result(statement, results) != 0) {
        cerr << "Result binding failed: "
             << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return false;
    }

    if (mysql_stmt_fetch(statement) != 0) {
        cerr << "Failed to fetch event details!" << endl;
        mysql_stmt_close(statement);
        return false;
    }

    cout << "\n========== EVENT DETAILS ==========\n";
    cout << "Event ID: " << resultEventId << endl;
    cout << "Title: " << string(title, titleLength) << endl;

    cout << "Description: ";
    if (descriptionIsNull) {
        cout << "No description";
    } else {
        cout << string(description, descriptionLength);
    }
    cout << endl;

    cout << "Date: " << string(eventDate, dateLength) << endl;
    cout << "Venue: " << string(venue, venueLength) << endl;
    cout << "Organizer: "
         << string(organizerName, organizerLength) << endl;

    cout << "===================================\n";

    mysql_stmt_close(statement);

    return true;
}


// ==========================================
// LIST ALL EVENTS
// ==========================================

bool EventManager::listAllEvents() {

    if (!db.isConnected()) {
        cout << "Database is not connected!" << endl;
        return false;
    }

    MYSQL_STMT* statement = mysql_stmt_init(db.connection);

    if (statement == nullptr) {
        cerr << "Failed to initialize SQL statement!" << endl;
        return false;
    }

    const char* query =
        "SELECT e.event_id, e.title, e.event_date, "
        "e.venue, u.name "
        "FROM events e "
        "JOIN users u ON e.organizer_id = u.user_id "
        "ORDER BY e.event_date";
    if (mysql_stmt_prepare(statement, query, strlen(query)) != 0) {

        cerr << "SQL preparation failed: "
             << mysql_stmt_error(statement) << endl;

        mysql_stmt_close(statement);
        return false;
    }


    if (mysql_stmt_execute(statement) != 0) {
        cerr << "Event listing failed: "

             << mysql_stmt_error(statement) << endl;

        mysql_stmt_close(statement);
        return false;
    }


    if (mysql_stmt_store_result(statement) != 0) {
        cerr << "Failed to store event results: "

             << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return false;

    }

    if (mysql_stmt_num_rows(statement) == 0) {
        cout << "No events available!" << endl;

        mysql_stmt_close(statement);
        return true;
    }


    int eventId = 0;

    char title[151] = {};

    char eventDate[20] = {};
    char venue[151] = {};
    char organizerName[101] = {};

    unsigned long titleLength = 0;

    unsigned long dateLength = 0;

    unsigned long venueLength = 0;
    unsigned long organizerLength = 0;


    MYSQL_BIND results[5] = {};

    results[0].buffer_type = MYSQL_TYPE_LONG;

    results[0].buffer = &eventId;


    results[1].buffer_type = MYSQL_TYPE_STRING;
    results[1].buffer = title;
    results[1].buffer_length = sizeof(title);

    results[1].length = &titleLength;

    results[2].buffer_type = MYSQL_TYPE_STRING;
    results[2].buffer = eventDate;
    results[2].buffer_length = sizeof(eventDate);
    results[2].length = &dateLength;

    results[3].buffer_type = MYSQL_TYPE_STRING;

    results[3].buffer = venue;
    results[3].buffer_length = sizeof(venue);
    results[3].length = &venueLength;

    results[4].buffer_type = MYSQL_TYPE_STRING;
    results[4].buffer = organizerName;
    results[4].buffer_length = sizeof(organizerName);

    results[4].length = &organizerLength;

    if (mysql_stmt_bind_result(statement, results) != 0) {
        cerr << "Result binding failed: "
             << mysql_stmt_error(statement) << endl;

        mysql_stmt_close(statement);
        return false;
    }

    cout << "\n========== ALL EVENTS ==========\n";

    while (mysql_stmt_fetch(statement) == 0) {

        cout << "\nEvent ID: " << eventId << endl;
        cout << "Title: " << string(title, titleLength) << endl;
        cout << "Date: " << string(eventDate, dateLength) << endl;
        cout << "Venue: " << string(venue, venueLength) << endl;
        cout << "Organizer: "
             << string(organizerName, organizerLength) << endl;

        cout << "--------------------------------\n";
    }

    mysql_stmt_close(statement);

    return true;
}

// ==========================================
// UPDATE EVENT
// ==========================================

bool EventManager::updateEvent(
    int eventId,
    const string& title,
    const string& description,
    const string& eventDate,
    const string& venue,
    int organizerId
) {

    // Check database connection
    if (!db.isConnected()) {
        cout << "Database is not connected!" << endl;
        return false;
    }

    // Validate input
    if (eventId <= 0 || organizerId <= 0 ||
        title.empty() || title.length() > 150 ||
        description.length() > 65535 ||
        !isValidEventDate(eventDate) ||
        venue.empty() || venue.length() > 150) {

        cout << "Invalid event information!" << endl;
        return false;
    }

    MYSQL_STMT* statement = mysql_stmt_init(db.connection);

    if (statement == nullptr) {
        cerr << "Statement initialization failed!" << endl;
        return false;
    }

    const char* query =
        "UPDATE events "
        "SET title = ?, description = ?, event_date = ?, venue = ? "
        "WHERE event_id = ? AND organizer_id = ?";

    if (mysql_stmt_prepare(statement, query, strlen(query)) != 0) {
        cerr << "Statement preparation failed: "
             << mysql_stmt_error(statement) << endl;

        mysql_stmt_close(statement);
        return false;
    }

    MYSQL_BIND parameters[6] = {};

    unsigned long titleLength = title.length();
    unsigned long descriptionLength = description.length();
    unsigned long dateLength = eventDate.length();
    unsigned long venueLength = venue.length();

    parameters[0].buffer_type = MYSQL_TYPE_STRING;
    parameters[0].buffer = (void*)title.c_str();
    parameters[0].buffer_length = titleLength;
    parameters[0].length = &titleLength;

    parameters[1].buffer_type = MYSQL_TYPE_STRING;
    parameters[1].buffer = (void*)description.c_str();
    parameters[1].buffer_length = descriptionLength;
    parameters[1].length = &descriptionLength;

    parameters[2].buffer_type = MYSQL_TYPE_STRING;
    parameters[2].buffer = (void*)eventDate.c_str();
    parameters[2].buffer_length = dateLength;
    parameters[2].length = &dateLength;

    parameters[3].buffer_type = MYSQL_TYPE_STRING;
    parameters[3].buffer = (void*)venue.c_str();
    parameters[3].buffer_length = venueLength;
    parameters[3].length = &venueLength;

    parameters[4].buffer_type = MYSQL_TYPE_LONG;
    parameters[4].buffer = &eventId;

    parameters[5].buffer_type = MYSQL_TYPE_LONG;
    parameters[5].buffer = &organizerId;

    if (mysql_stmt_bind_param(statement, parameters) != 0) {
        cerr << "Parameter binding failed: "
             << mysql_stmt_error(statement) << endl;

        mysql_stmt_close(statement);
        return false;
    }

    if (mysql_stmt_execute(statement) != 0) {
        cerr << "Event update failed: "
             << mysql_stmt_error(statement) << endl;

        mysql_stmt_close(statement);
        return false;
    }

    my_ulonglong affectedRows = mysql_stmt_affected_rows(statement);

    mysql_stmt_close(statement);

    // If no rows changed, check whether the event belongs to this organizer.
    // This also handles an update where all values were already unchanged.
    if (affectedRows == 0) {

        MYSQL_STMT* checkStatement = mysql_stmt_init(db.connection);

        if (checkStatement == nullptr) {
            cerr << "Verification statement initialization failed!" << endl;
            return false;
        }

        const char* checkQuery =
            "SELECT event_id FROM events "
            "WHERE event_id = ? AND organizer_id = ?";

        if (mysql_stmt_prepare(
                checkStatement, checkQuery, strlen(checkQuery)) != 0) {

            cerr << "Verification preparation failed: "
                 << mysql_stmt_error(checkStatement) << endl;

            mysql_stmt_close(checkStatement);
            return false;
        }

        MYSQL_BIND checkParameters[2] = {};

        checkParameters[0].buffer_type = MYSQL_TYPE_LONG;
        checkParameters[0].buffer = &eventId;

        checkParameters[1].buffer_type = MYSQL_TYPE_LONG;
        checkParameters[1].buffer = &organizerId;

        if (mysql_stmt_bind_param(checkStatement, checkParameters) != 0 ||
            mysql_stmt_execute(checkStatement) != 0) {

            cerr << "Event verification failed: "
                 << mysql_stmt_error(checkStatement) << endl;

            mysql_stmt_close(checkStatement);
            return false;
        }

        int foundEventId = 0;

        MYSQL_BIND result = {};

        result.buffer_type = MYSQL_TYPE_LONG;
        result.buffer = &foundEventId;

        if (mysql_stmt_bind_result(checkStatement, &result) != 0) {
            cerr << "Verification result binding failed: "
                 << mysql_stmt_error(checkStatement) << endl;

            mysql_stmt_close(checkStatement);
            return false;
        }

        bool eventExists = (mysql_stmt_fetch(checkStatement) == 0);

        mysql_stmt_close(checkStatement);

        if (!eventExists) {
            cout << "Event not found or you are not its organizer!"
                 << endl;
            return false;
        }

        cout << "No changes needed. Event information is already up to date."
             << endl;

        return true;
    }

    cout << "Event updated successfully!" << endl;

    return true;
}
// ==========================================
// DELETE EVENT
// ==========================================

bool EventManager::deleteEvent(int eventId, int organizerId) {

    // Check database connection
    if (!db.isConnected()) {
        cout << "Database is not connected!" << endl;
        return false;
    }

    // Validate input
    if (eventId <= 0 || organizerId <= 0) {
        cout << "Invalid event ID or organizer ID!" << endl;
        return false;
    }

    MYSQL_STMT* statement = mysql_stmt_init(db.connection);

    if (statement == nullptr) {
        cerr << "Statement initialization failed!" << endl;
        return false;
    }

    const char* query =
        "DELETE FROM events "
        "WHERE event_id = ? AND organizer_id = ?";

    if (mysql_stmt_prepare(statement, query, strlen(query)) != 0) {
        cerr << "Statement preparation failed: "
             << mysql_stmt_error(statement) << endl;

        mysql_stmt_close(statement);
        return false;
    }

    MYSQL_BIND parameters[2] = {};

    parameters[0].buffer_type = MYSQL_TYPE_LONG;
    parameters[0].buffer = &eventId;

    parameters[1].buffer_type = MYSQL_TYPE_LONG;
    parameters[1].buffer = &organizerId;

    if (mysql_stmt_bind_param(statement, parameters) != 0) {
        cerr << "Parameter binding failed: "
             << mysql_stmt_error(statement) << endl;

        mysql_stmt_close(statement);
        return false;
    }

    if (mysql_stmt_execute(statement) != 0) {
        cerr << "Event deletion failed: "
             << mysql_stmt_error(statement) << endl;

        mysql_stmt_close(statement);
        return false;
    }

    my_ulonglong affectedRows = mysql_stmt_affected_rows(statement);

    mysql_stmt_close(statement);

    if (affectedRows == 0) {
        cout << "Event not found or you are not its organizer!"
             << endl;
        return false;
    }

    cout << "Event deleted successfully!" << endl;

    return true;
}
