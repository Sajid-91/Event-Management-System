
#include <iostream>
#include "Database.h"
#include "EventManager.h"

using namespace std;

int main() {

    Database& db = Database::getInstance();

    if (!db.connect()) {
        cout << "Database connection failed!" << endl;
        return 1;
    }

    EventManager events(db);

    int passed = 0;
    int failed = 0;

    auto test = [&](const string& description, bool result) {
        cout << description << ": "
             << (result ? "Passed!" : "Failed!") << endl;

        if (result) {
            passed++;
        } else {
            failed++;
        }
    };

    cout << "\n========== EVENT VIEWING TEST ==========\n";

    // Test 1: View an existing event
    cout << "\nTest 1: View Existing Event" << endl;

    bool existingEvent = events.viewEvent(2);

    test("View event with ID 2", existingEvent);

    // Test 2: Reject invalid event ID
    cout << "\nTest 2: Invalid Event ID" << endl;

    bool invalidId = !events.viewEvent(-1);

    test("Reject negative event ID", invalidId);

    // Test 3: Reject non-existing event
    cout << "\nTest 3: Non-existing Event" << endl;

    bool missingEvent = !events.viewEvent(999999);

    test("Reject non-existing event ID", missingEvent);

    cout << "\n========== EVENT LISTING TEST ==========\n";

    // Test 4: List all events
    cout << "\nTest 4: List All Events" << endl;

    bool listedEvents = events.listAllEvents();

    test("List all events", listedEvents);

    cout << "\n========== TEST SUMMARY ==========\n";
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    return failed == 0 ? 0 : 1;
}
