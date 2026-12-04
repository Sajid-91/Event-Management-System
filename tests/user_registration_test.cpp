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

    // Test 1: Duplicate email
    cout << "\nTest 1: Duplicate Email" << endl;

    if (!userManager.registerUser(
        "Another Student",
        "registration_test_2026@example.com",
        "AnotherPass123",
        "participant")) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 2: Empty name
    cout << "\nTest 2: Empty Name" << endl;

    if (!userManager.registerUser(
        "",
        "emptyname@example.com",
        "ValidPass123",
        "participant")) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 3: Empty email
    cout << "\nTest 3: Empty Email" << endl;

    if (!userManager.registerUser(
        "Test User",
        "",
        "ValidPass123",
        "participant")) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 4: Empty password
    cout << "\nTest 4: Empty Password" << endl;

    if (!userManager.registerUser(
        "Test User",
        "emptypassword@example.com",
        "",
        "participant")) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 5: Short password
    cout << "\nTest 5: Short Password" << endl;

    if (!userManager.registerUser(
        "Test User",
        "shortpassword@example.com",
        "12345",
        "participant")) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 6: Invalid role
    cout << "\nTest 6: Invalid Role" << endl;

    if (!userManager.registerUser(
        "Test User",
        "invalidrole@example.com",
        "ValidPass123",
        "admin")) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    cout << "\n========== TEST SUMMARY ==========" << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    return failed == 0 ? 0 : 1;
}
