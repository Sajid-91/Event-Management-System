#include "RegistrationManager.h"
#include <iostream>

using namespace std;

int main() {

    Database& db = Database::getInstance();

    if (!db.connect()) {
        cout << "Database connection failed!" << endl;
        return 1;
    }

    RegistrationManager manager(db);

    cout << "\n========== EVENT REGISTRATION TEST ==========" << endl;

    // Test 1: Register participant
    cout << "\nTest 1: Event Registration" << endl;
    bool registered = manager.registerForEvent(1, 6);
    cout << (registered ? "Passed!" : "Failed!") << endl;

    // Test 2: View participants
    cout << "\nTest 2: View Participants" << endl;
    manager.viewParticipants(6);

    // Test 3: Cancel registration
    cout << "\nTest 3: Cancel Registration" << endl;
    bool cancelled = manager.cancelRegistration(1, 6);
    cout << (cancelled ? "Passed!" : "Failed!") << endl;

    // Test 4: View participants after cancellation
    cout << "\nTest 4: Verify Participant Removal" << endl;
    manager.viewParticipants(6);

    db.disconnect();

    return 0;
}
