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

    int userId = 0;
    string name;
    string role;

    int passed = 0;
    int failed = 0;

    // Test 1: Correct email and password
    cout << "\nTest 1: Correct Login" << endl;

    if (userManager.loginUser(
        "registration_test_2026@example.com",
        "TestPass123",
        userId,
        name,
        role
    )) {
        cout << "Passed! User: " << name
             << ", ID: " << userId
             << ", Role: " << role << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 2: Incorrect password
    cout << "\nTest 2: Incorrect Password" << endl;

    if (!userManager.loginUser(
        "registration_test_2026@example.com",
        "WrongPassword123",
        userId,
        name,
        role
    )) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 3: Unknown email
    cout << "\nTest 3: Unknown Email" << endl;

    if (!userManager.loginUser(
        "unknown_user@example.com",
        "SomePassword123",
        userId,
        name,
        role
    )) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 4: Empty email
    cout << "\nTest 4: Empty Email" << endl;

    if (!userManager.loginUser(
        "",
        "TestPass123",
        userId,
        name,
        role
    )) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 5: Empty password
    cout << "\nTest 5: Empty Password" << endl;

    if (!userManager.loginUser(
        "registration_test_2026@example.com",
        "",
        userId,
        name,
        role
    )) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    cout << "\n========== LOGIN TEST SUMMARY ==========" << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    return failed == 0 ? 0 : 1;
}
