
#include <iostream>
#include <string>

#include "Database.h"
#include "UserManager.h"
#include "AuthManager.h"
#include "ProfileService.h"

using namespace std;

int main() {
    Database& db = Database::getInstance();

    if (!db.connect()) {
        cout << "Database connection failed!" << endl;
        return 1;
    }

    UserManager users(db);
    AuthManager auth;
    ProfileService profiles(auth, users);

    const string testName = "Integration Test Student";
    const string testEmail = "integration_test_2026@example.com";
    const string testPassword = "IntegrationPass123";
    const string testRole = "participant";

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

    cout << "\n========== USER MANAGEMENT INTEGRATION TEST ==========\n";

    // Test 1: Register a new user
    cout << "\nTest 1: User Registration" << endl;

    bool registered = users.registerUser(
        testName,
        testEmail,
        testPassword,
        testRole
    );

    test("Register new user", registered);

    // Test 2: Reject duplicate registration
    cout << "\nTest 2: Duplicate Registration" << endl;

    bool duplicateRejected = !users.registerUser(
        testName,
        testEmail,
        testPassword,
        testRole
    );

    test("Reject duplicate email", duplicateRejected);

    // Test 3: Login with correct credentials
    cout << "\nTest 3: User Login" << endl;

    int userId = 0;
    string name;
    string role;

    bool loginSuccess = users.loginUser(
        testEmail,
        testPassword,
        userId,
        name,
        role
    );

    test("Login with correct credentials",
         loginSuccess && userId > 0 &&
         name == testName && role == testRole);

    // Test 4: Reject incorrect password
    cout << "\nTest 4: Invalid Login" << endl;

    int invalidUserId = 0;
    string invalidName;
    string invalidRole;

    bool invalidLoginRejected = !users.loginUser(
        testEmail,
        "WrongPassword123",
        invalidUserId,
        invalidName,
        invalidRole
    );

    test("Reject incorrect password", invalidLoginRejected);

    // Create a session after successful login
    string token;

    if (loginSuccess) {
        token = auth.createSession(userId, name, role);
    }

    // Test 5: Session authentication
    cout << "\nTest 5: Session Authentication" << endl;

    test("Create and authenticate session",
         !token.empty() && auth.isAuthenticated(token));

    // Test 6: Role authorization
    cout << "\nTest 6: Role Authorization" << endl;

    test("Allow participant role",
         !token.empty() && auth.hasRole(token, "participant"));

    test("Reject organizer role",
         !token.empty() && !auth.hasRole(token, "organizer"));

    // Test 7: View profile
    cout << "\nTest 7: View User Profile" << endl;

    string profileName;
    string profileEmail;
    string profileRole;

    bool profileViewed = profiles.getMyProfile(
        token,
        profileName,
        profileEmail,
        profileRole
    );

    test("View profile using session",
         profileViewed &&
         profileName == testName &&
         profileEmail == testEmail &&
         profileRole == testRole);

    // Test 8: Update profile
    cout << "\nTest 8: Update User Profile" << endl;

    bool profileUpdated = profiles.updateMyProfile(
        token,
        "Updated Integration Student",
        "updated_integration_2026@example.com"
    );

    test("Update profile using valid session", profileUpdated);

    // Test 9: Verify updated profile
    cout << "\nTest 9: Verify Profile Update" << endl;

    bool updateVerified = profiles.getMyProfile(
        token,
        profileName,
        profileEmail,
        profileRole
    );

    test("Verify updated profile",
         updateVerified &&
         profileName == "Updated Integration Student" &&
         profileEmail == "updated_integration_2026@example.com");

    // Restore original profile before cleanup
    cout << "\nRestoring Original Test Profile..." << endl;

    bool restored = false;

    if (profileUpdated) {
        restored = profiles.updateMyProfile(
            token,
            testName,
            testEmail
        );
    }

    bool restorationVerified = false;

    if (restored) {
        restorationVerified = profiles.getMyProfile(
            token,
            profileName,
            profileEmail,
            profileRole
        ) &&
        profileName == testName &&
        profileEmail == testEmail &&
        profileRole == testRole;
    }

    // Test 10: Verify profile restoration
    cout << "\nTest 10: Restore Original Profile" << endl;

    test("Restore original test profile", restorationVerified);

    // Test 11: Logout
    cout << "\nTest 11: User Logout" << endl;

    bool logoutSuccess = !token.empty() && auth.logout(token);

    test("Logout successfully", logoutSuccess);

    // Test 12: Reject authentication after logout
    cout << "\nTest 12: Authentication After Logout" << endl;

    test("Reject logged-out session",
         !auth.isAuthenticated(token));

    // Test 13: Reject profile access after logout
    cout << "\nTest 13: Profile Access After Logout" << endl;

    test("Reject profile access after logout",
         !profiles.getMyProfile(
             token,
             profileName,
             profileEmail,
             profileRole
         ));

    cout << "\n========== INTEGRATION TEST SUMMARY ==========\n";
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    return failed == 0 ? 0 : 1;
}
