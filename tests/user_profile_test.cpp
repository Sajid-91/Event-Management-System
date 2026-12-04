
#include <iostream>
#include "Database.h"
#include "UserManager.h"

using namespace std;

int main() {
    Database& db = Database::getInstance();

    if (!db.connect()) {
        cout << "Database connection failed!" << endl;
        return 1;
    }

    UserManager userManager(db);

    int passed = 0;
    int failed = 0;

    int userId = 1;

    string name;
    string email;
    string role;

    // Original test account information
    string originalName = "Test Student";
    string originalEmail = "registration_test_2026@example.com";

    // Updated test account information
    string updatedName = "Updated Test Student";
    string updatedEmail = "updated_registration_test_2026@example.com";

    // Test 1: View user profile
    cout << "\nTest 1: View User Profile" << endl;

    if (userManager.getUserProfile(userId, name, email, role) &&
        name == originalName &&
        email == originalEmail &&
        role == "participant") {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 2: Update user profile
    cout << "\nTest 2: Update User Profile" << endl;

    if (userManager.updateUserProfile(
        userId, updatedName, updatedEmail)) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 3: Verify updated profile
    cout << "\nTest 3: Verify Updated Profile" << endl;

    if (userManager.getUserProfile(userId, name, email, role) &&
        name == updatedName &&
        email == updatedEmail) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 4: Invalid user ID
    cout << "\nTest 4: Invalid User ID" << endl;

    if (!userManager.getUserProfile(99999, name, email, role)) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 5: Empty name
    cout << "\nTest 5: Empty Name" << endl;

    if (!userManager.updateUserProfile(
        userId, "", updatedEmail)) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 6: Empty email
    cout << "\nTest 6: Empty Email" << endl;

    if (!userManager.updateUserProfile(
        userId, updatedName, "")) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Restore original account information
    cout << "\nRestoring Original Test Account..." << endl;

    bool restored = userManager.updateUserProfile(
        userId, originalName, originalEmail
    );

    // Test 7: Verify restoration
    cout << "\nTest 7: Restore Original Profile" << endl;

    if (restored &&
        userManager.getUserProfile(userId, name, email, role) &&
        name == originalName &&
        email == originalEmail) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed! Please check the database account." << endl;
        failed++;
    }

    cout << "\n========== PROFILE TEST SUMMARY ==========" << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    return failed == 0 ? 0 : 1;
}
