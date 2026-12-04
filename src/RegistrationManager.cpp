
#include "RegistrationManager.h"

#include <iostream>
#include <cstring>

using namespace std;

RegistrationManager::RegistrationManager(Database& database)
    : db(database) {
}

// ==========================================
// EVENT REGISTRATION
// ==========================================

bool RegistrationManager::registerForEvent(int userId, int eventId) {

    if (!db.isConnected() || userId <= 0 || eventId <= 0) {
        cout << "Invalid connection or IDs!" << endl;
        return false;
    }

    const char* userQuery =
        "SELECT user_id FROM users "
        "WHERE user_id = ? AND role = 'participant'";

    MYSQL_STMT* userStatement = mysql_stmt_init(db.connection);

    if (!userStatement) return false;

    if (mysql_stmt_prepare(userStatement, userQuery,
                           strlen(userQuery)) != 0) {
        mysql_stmt_close(userStatement);
        return false;
    }

    MYSQL_BIND userParameter = {};
    userParameter.buffer_type = MYSQL_TYPE_LONG;
    userParameter.buffer = &userId;

    if (mysql_stmt_bind_param(userStatement, &userParameter) != 0 ||
        mysql_stmt_execute(userStatement) != 0) {
        mysql_stmt_close(userStatement);
        return false;
    }

    int foundUserId = 0;
    MYSQL_BIND userResult = {};
    userResult.buffer_type = MYSQL_TYPE_LONG;
    userResult.buffer = &foundUserId;

    mysql_stmt_bind_result(userStatement, &userResult);

    bool validUser = mysql_stmt_fetch(userStatement) == 0;
    mysql_stmt_close(userStatement);

    if (!validUser) {
        cout << "Participant not found!" << endl;
        return false;
    }

    const char* eventQuery =
        "SELECT event_id FROM events WHERE event_id = ?";

    MYSQL_STMT* eventStatement = mysql_stmt_init(db.connection);

    if (!eventStatement) return false;

    if (mysql_stmt_prepare(eventStatement, eventQuery,
                           strlen(eventQuery)) != 0) {
        mysql_stmt_close(eventStatement);
        return false;
    }

    MYSQL_BIND eventParameter = {};
    eventParameter.buffer_type = MYSQL_TYPE_LONG;
    eventParameter.buffer = &eventId;

    if (mysql_stmt_bind_param(eventStatement, &eventParameter) != 0 ||
        mysql_stmt_execute(eventStatement) != 0) {
        mysql_stmt_close(eventStatement);
        return false;
    }

    int foundEventId = 0;
    MYSQL_BIND eventResult = {};
    eventResult.buffer_type = MYSQL_TYPE_LONG;
    eventResult.buffer = &foundEventId;

    mysql_stmt_bind_result(eventStatement, &eventResult);

    bool validEvent = mysql_stmt_fetch(eventStatement) == 0;
    mysql_stmt_close(eventStatement);

    if (!validEvent) {
        cout << "Event not found!" << endl;
        return false;
    }

    const char* insertQuery =
        "INSERT INTO registrations (user_id, event_id) VALUES (?, ?)";

    MYSQL_STMT* insertStatement = mysql_stmt_init(db.connection);

    if (!insertStatement) return false;

    if (mysql_stmt_prepare(insertStatement, insertQuery,
                           strlen(insertQuery)) != 0) {
        mysql_stmt_close(insertStatement);
        return false;
    }

    MYSQL_BIND parameters[2] = {};

    parameters[0].buffer_type = MYSQL_TYPE_LONG;
    parameters[0].buffer = &userId;

    parameters[1].buffer_type = MYSQL_TYPE_LONG;
    parameters[1].buffer = &eventId;

    if (mysql_stmt_bind_param(insertStatement, parameters) != 0 ||
        mysql_stmt_execute(insertStatement) != 0) {

        if (mysql_stmt_errno(insertStatement) == 1062) {
            cout << "You are already registered for this event!" << endl;
        } else {
            cerr << mysql_stmt_error(insertStatement) << endl;
        }

        mysql_stmt_close(insertStatement);
        return false;
    }

    mysql_stmt_close(insertStatement);

    cout << "Event registration successful!" << endl;
    return true;
}

// ==========================================
// REGISTRATION CANCELLATION
// ==========================================

bool RegistrationManager::cancelRegistration(int userId, int eventId) {

    if (!db.isConnected() || userId <= 0 || eventId <= 0) {
        cout << "Invalid connection or IDs!" << endl;
        return false;
    }

    const char* query =
        "DELETE FROM registrations WHERE user_id = ? AND event_id = ?";

    MYSQL_STMT* statement = mysql_stmt_init(db.connection);

    if (!statement) return false;

    if (mysql_stmt_prepare(statement, query, strlen(query)) != 0) {
        mysql_stmt_close(statement);
        return false;
    }

    MYSQL_BIND parameters[2] = {};

    parameters[0].buffer_type = MYSQL_TYPE_LONG;
    parameters[0].buffer = &userId;

    parameters[1].buffer_type = MYSQL_TYPE_LONG;
    parameters[1].buffer = &eventId;

    if (mysql_stmt_bind_param(statement, parameters) != 0 ||
        mysql_stmt_execute(statement) != 0) {
        cerr << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return false;
    }

    my_ulonglong affectedRows = mysql_stmt_affected_rows(statement);

    mysql_stmt_close(statement);

    if (affectedRows == 0) {
        cout << "Registration not found!" << endl;
        return false;
    }

    cout << "Registration cancelled successfully!" << endl;
    return true;
}

// ==========================================
// VIEW EVENT PARTICIPANTS
// ==========================================

void RegistrationManager::viewParticipants(int eventId) {

    if (!db.isConnected() || eventId <= 0) {
        cout << "Invalid database connection or event ID!" << endl;
        return;
    }

    const char* query =
        "SELECT u.user_id, u.name, u.email, r.registration_date "
        "FROM registrations r "
        "JOIN users u ON r.user_id = u.user_id "
        "WHERE r.event_id = ? "
        "ORDER BY r.registration_date";

    MYSQL_STMT* statement = mysql_stmt_init(db.connection);

    if (!statement) {
        cout << "Statement initialization failed!" << endl;
        return;
    }

    if (mysql_stmt_prepare(statement, query, strlen(query)) != 0) {
        cout << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return;
    }

    MYSQL_BIND parameter = {};
    parameter.buffer_type = MYSQL_TYPE_LONG;
    parameter.buffer = &eventId;

    if (mysql_stmt_bind_param(statement, &parameter) != 0 ||
        mysql_stmt_execute(statement) != 0) {
        cout << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return;
    }

    int userId;
    char name[151];
    char email[256];
    char registrationDate[30];

    unsigned long nameLength;
    unsigned long emailLength;
    unsigned long dateLength;

    MYSQL_BIND results[4] = {};

    results[0].buffer_type = MYSQL_TYPE_LONG;
    results[0].buffer = &userId;

    results[1].buffer_type = MYSQL_TYPE_STRING;
    results[1].buffer = name;
    results[1].buffer_length = sizeof(name);
    results[1].length = &nameLength;

    results[2].buffer_type = MYSQL_TYPE_STRING;
    results[2].buffer = email;
    results[2].buffer_length = sizeof(email);
    results[2].length = &emailLength;

    results[3].buffer_type = MYSQL_TYPE_STRING;
    results[3].buffer = registrationDate;
    results[3].buffer_length = sizeof(registrationDate);
    results[3].length = &dateLength;

    if (mysql_stmt_bind_result(statement, results) != 0) {
        cout << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return;
    }

    cout << "\n========== EVENT PARTICIPANTS ==========" << endl;

    bool found = false;
    int count = 0;

    while (mysql_stmt_fetch(statement) == 0) {

        name[nameLength < sizeof(name) ? nameLength : sizeof(name)-1] = '\0';
        email[emailLength < sizeof(email) ? emailLength : sizeof(email)-1] = '\0';
        registrationDate[dateLength < sizeof(registrationDate) ? dateLength : sizeof(registrationDate)-1] = '\0';

        found = true;
        count++;

        cout << "\nParticipant " << count << endl;
        cout << "User ID: " << userId << endl;
        cout << "Name: " << name << endl;
        cout << "Email: " << email << endl;
        cout << "Registration Date: " << registrationDate << endl;
    }

    if (!found) {
        cout << "No participants registered for this event." << endl;
    }

    cout << "\nTotal Participants: " << count << endl;

    mysql_stmt_close(statement);
}
