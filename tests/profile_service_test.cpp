
#include <iostream>
#include "Database.h"
#include "UserManager.h"
#include "AuthManager.h"
#include "ProfileService.h"

using namespace std;

int main() {
    Database& db = Database::getInstance();

    if (!db.connect()) {
        return 1;
    }

    UserManager users(db);
    AuthManager auth;

    ProfileService profiles(auth, users);

    int userId = 1;
    string name, email, role;

    // Create a valid session for user 1
    string validToken = auth.createSession(
        userId, "Test Student", "participant"
    );

    int passed = 0;
    int failed = 0;

    // Test 1: View profile with valid token
    cout << "\nTest 1: Valid Session Profile Access" << endl;

    if (profiles.getMyProfile(validToken, name, email, role) &&
        name == "Test Student" &&
        email == "registration_test_2026@example.com") {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 2: Reject invalid token
    cout << "\nTest 2: Invalid Session Profile Access" << endl;

    if (!profiles.getMyProfile("invalid_token", name, email, role)) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 3: Update profile with valid token
    cout << "\nTest 3: Update Profile With Valid Session" << endl;

    if (profiles.updateMyProfile(
        validToken,
        "Updated Test Student",
        "updated_registration_test_2026@example.com"
    )) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 4: Reject update with invalid token
    cout << "\nTest 4: Reject Update With Invalid Session" << endl;

    if (!profiles.updateMyProfile(
        "invalid_token",
        "Another Student",
        "another_student@example.com"
    )) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Restore original profile
    cout << "\nRestoring Original Profile..." << endl;

    bool restored = profiles.updateMyProfile(
        validToken,
        "Test Student",
        "registration_test_2026@example.com"
    );

    // Test 5: Verify restoration
    cout << "\nTest 5: Restore Original Profile" << endl;

    if (restored &&
        profiles.getMyProfile(validToken, name, email, role) &&
        name == "Test Student" &&
        email == "registration_test_2026@example.com") {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed! Check the database account." << endl;
        failed++;
    }

    cout << "\n========== PROFILE SERVICE TEST SUMMARY ==========" << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    return failed == 0 ? 0 : 1;
}
