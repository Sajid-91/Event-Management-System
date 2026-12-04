


#include "EventManager.h"
#include "Database.h"

#include <iostream>
#include <string>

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

    cout << "\n========== EVENT UPDATING TEST ==========\n";

    // Test 1: Update an existing event
    cout << "\nTest 1: Update Existing Event\n";

    if (events.updateEvent(
            2,
            "Updated CSE Tech Fest 2026",
            "Updated event description",
            "2026-12-20 10:00:00",
            "RUET Auditorium",
            15)) {

        cout << "Update existing event: Passed!\n";
        passed++;
    } else {
        cout << "Update existing event: Failed!\n";
        failed++;
    }

    // Test 2: Reject invalid event ID
    cout << "\nTest 2: Reject Invalid Event ID\n";

    if (!events.updateEvent(
            -1,
            "Invalid Event",
            "Invalid description",
            "2026-12-20 10:00:00",
            "RUET",
            15)) {

        cout << "Reject invalid event ID: Passed!\n";
        passed++;
    } else {
        cout << "Reject invalid event ID: Failed!\n";
        failed++;
    }

    // Test 3: Reject event owned by another organizer
    cout << "\nTest 3: Reject Unauthorized Update\n";

    if (!events.updateEvent(
            2,
            "Unauthorized Update",
            "This update should be rejected",
            "2026-12-20 10:00:00",
            "RUET",
            999999)) {

        cout << "Reject unauthorized update: Passed!\n";
        passed++;
    } else {
        cout << "Reject unauthorized update: Failed!\n";
        failed++;
    }

    // Test 4: Verify updated event details
    cout << "\nTest 4: Verify Updated Event\n";

    if (events.viewEvent(2)) {
        cout << "Display updated event: Passed!\n";
        passed++;
    } else {
        cout << "Display updated event: Failed!\n";
        failed++;
    }

    cout << "\n========== TEST SUMMARY ==========\n";
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;
    cout << "==================================\n";

    db.disconnect();

    return failed == 0 ? 0 : 1;
}
