#include <iostream>
#include "AuthManager.h"

using namespace std;

int main() {
    AuthManager auth;

    int passed = 0;
    int failed = 0;

    int userId = 1;
    string name = "Test Student";
    string role = "participant";

    // Test 1: Create session
    cout << "\nTest 1: Create Session" << endl;

    string token = auth.createSession(userId, name, role);

    if (!token.empty()) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 2: Check authentication
    cout << "\nTest 2: Check Authentication" << endl;

    if (auth.isAuthenticated(token)) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 3: Get user information
    cout << "\nTest 3: Get User Information" << endl;

    int foundId = 0;
    string foundName;
    string foundRole;

    if (auth.getUser(token, foundId, foundName, foundRole) &&
        foundId == userId &&
        foundName == name &&
        foundRole == role) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 4: Check correct role
    cout << "\nTest 4: Check Correct Role" << endl;

    if (auth.hasRole(token, "participant")) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 5: Reject incorrect role
    cout << "\nTest 5: Reject Incorrect Role" << endl;

    if (!auth.hasRole(token, "organizer")) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 6: Reject invalid token
    cout << "\nTest 6: Reject Invalid Token" << endl;

    if (!auth.isAuthenticated("invalid-token")) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    // Test 7: Logout
    cout << "\nTest 7: Logout" << endl;

    if (auth.logout(token) && !auth.isAuthenticated(token)) {
        cout << "Passed!" << endl;
        passed++;
    } else {
        cout << "Failed!" << endl;
        failed++;
    }

    cout << "\n========== AUTHENTICATION TEST SUMMARY ==========" << endl;
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    return failed == 0 ? 0 : 1;
}
