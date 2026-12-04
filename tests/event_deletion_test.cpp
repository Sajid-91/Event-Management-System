#include "EventManager.h"
#include "Database.h"

#include <iostream>
#include <mysql.h>
#include <cstdlib>

using namespace std;

int main() {

    int passed = 0;
    int failed = 0;

    Database& db = Database::getInstance();

    if (!db.connect()) {
        cout << "Database connection failed!" << endl;
        return 1;
    }

    EventManager events(db);
    MYSQL* connection = db.getConnection();

    const string title = "Deletion Test Temporary Event";

    cout << "\n========== EVENT DELETION TEST ==========\n";

    // Remove an old temporary event from the previous test attempt.
    cout << "\nCleaning Previous Test Data\n";

    if (mysql_query(connection,
        "SELECT event_id FROM events "
        "WHERE title = 'Deletion Test Temporary Event' "
        "AND organizer_id = 15 "
        "ORDER BY event_id DESC LIMIT 1") != 0) {

        cout << mysql_error(connection) << endl;
        db.disconnect();
        return 1;
    }

    MYSQL_RES* result = mysql_store_result(connection);
    int oldEventId = 0;

    if (result) {
        MYSQL_ROW row = mysql_fetch_row(result);

        if (row && row[0]) {
            oldEventId = atoi(row[0]);
        }

        mysql_free_result(result);
    }

    if (oldEventId > 0) {
        if (!events.deleteEvent(oldEventId, 15)) {
            cout << "Could not clean previous test event!" << endl;
            db.disconnect();
            return 1;
        }
    }

    // Test 1: Reject invalid event ID
    cout << "\nTest 1: Reject Invalid Event ID\n";

    if (!events.deleteEvent(-1, 15)) {
        cout << "Passed!\n";
        passed++;
    } else {
        cout << "Failed!\n";
        failed++;
    }

    // Test 2: Reject unauthorized deletion
    cout << "\nTest 2: Reject Unauthorized Deletion\n";

    if (!events.deleteEvent(2, 999999)) {
        cout << "Passed!\n";
        passed++;
    } else {
        cout << "Failed!\n";
        failed++;
    }

    // Test 3: Create a temporary event
    cout << "\nTest 3: Create Temporary Event\n";

    if (events.createEvent(
            title,
            "Temporary event for deletion testing",
            "2027-02-15 10:00:00",
            "RUET Test Venue",
            15)) {

        cout << "Passed!\n";
        passed++;
    } else {
        cout << "Failed!\n";
        failed++;
        db.disconnect();
        return 1;
    }

    // Find the newly created event ID
    cout << "\nFinding Temporary Event ID\n";

    if (mysql_query(connection,
        "SELECT event_id FROM events "
        "WHERE title = 'Deletion Test Temporary Event' "
        "AND organizer_id = 15 "
        "ORDER BY event_id DESC LIMIT 1") != 0) {

        cout << mysql_error(connection) << endl;
        db.disconnect();
        return 1;
    }

    result = mysql_store_result(connection);
    int eventId = 0;

    if (result) {
        MYSQL_ROW row = mysql_fetch_row(result);

        if (row && row[0]) {
            eventId = atoi(row[0]);
        }

        mysql_free_result(result);
    }

    if (eventId <= 0) {
        cout << "Temporary event ID not found!" << endl;
        db.disconnect();
        return 1;
    }

    cout << "Temporary Event ID: " << eventId << endl;

    // Test 4: Delete temporary event
    cout << "\nTest 4: Delete Temporary Event\n";

    if (events.deleteEvent(eventId, 15)) {
        cout << "Passed!\n";
        passed++;
    } else {
        cout << "Failed!\n";
        failed++;
    }

    // Test 5: Verify deletion
    cout << "\nTest 5: Verify Deleted Event\n";

    if (!events.viewEvent(eventId)) {
        cout << "Passed!\n";
        passed++;
    } else {
        cout << "Failed!\n";
        failed++;
    }

    cout << "\n========== TEST SUMMARY ==========\n";
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    cout << "==================================\n";

    db.disconnect();

    return failed == 0 ? 0 : 1;
}
