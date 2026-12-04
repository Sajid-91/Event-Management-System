
#include <iostream>
#include <string>

#include "Database.h"
#include "UserManager.h"
#include "EventManager.h"

using namespace std;

int main() {
    Database& db = Database::getInstance();

    if (!db.connect()) {
        cout << "Database connection failed!" << endl;
        return 1;
    }

    UserManager users(db);
    EventManager events(db);

    const string testName = "Event Test Organizer";
    const string testEmail = "event_test_organizer_2026@example.com";
    const string testPassword = "EventTestPass123";

    int organizerId = 0;
    string name;
    string role;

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

    cout << "\n========== EVENT CREATION TEST ==========\n";

    // Test setup: Create a temporary organizer account
    cout << "\nTest Setup: Organizer Account" << endl;

    bool registered = users.registerUser(
        testName,
        testEmail,
        testPassword,
        "organizer"
    );

    bool loginSuccess = users.loginUser(
        testEmail,
        testPassword,
        organizerId,
        name,
        role
    );

    test(
        "Create or access test organizer account",
        (registered || loginSuccess) &&
        loginSuccess &&
        organizerId > 0 &&
        role == "organizer"
    );

    if (!loginSuccess || organizerId <= 0 ||
        role != "organizer") {
        cout << "Cannot continue without organizer account!"
             << endl;
        return 1;
    }

    // Test 1: Create a valid event
    cout << "\nTest 1: Valid Event Creation" << endl;

    bool created = events.createEvent(
        "CSE Tech Fest 2026",
        "A technology festival for CSE students.",
        "2026-12-20 10:00:00",
        "RUET Auditorium",
        organizerId
    );

    test("Create event with valid information", created);

    // Test 2: Reject empty title
    cout << "\nTest 2: Empty Event Title" << endl;

    bool emptyTitleRejected = !events.createEvent(
        "",
        "Test description",
        "2026-12-20 10:00:00",
        "RUET Auditorium",
        organizerId
    );

    test("Reject empty event title", emptyTitleRejected);

    // Test 3: Reject invalid date
    cout << "\nTest 3: Invalid Event Date" << endl;

    bool invalidDateRejected = !events.createEvent(
        "Invalid Date Event",
        "Test description",
        "2026-02-30 10:00:00",
        "RUET Auditorium",
        organizerId
    );

    test("Reject invalid calendar date", invalidDateRejected);

    // Test 4: Reject invalid organizer ID
    cout << "\nTest 4: Invalid Organizer ID" << endl;

    bool invalidOrganizerRejected = !events.createEvent(
        "Invalid Organizer Event",
        "Test description",
        "2026-12-20 10:00:00",
        "RUET Auditorium",
        999999
    );

    test("Reject non-existing organizer", invalidOrganizerRejected);

    // Test 5: Reject participant account
    cout << "\nTest 5: Participant Authorization" << endl;

    bool participantRejected = !events.createEvent(
        "Unauthorized Event",
        "A participant must not create events.",
        "2026-12-20 10:00:00",
        "RUET Auditorium",
        1
    );

    test("Reject participant event creation", participantRejected);

    cout << "\n========== TEST SUMMARY ==========\n";
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    return failed == 0 ? 0 : 1;
}
