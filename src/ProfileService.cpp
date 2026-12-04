
#include "ProfileService.h"

using namespace std;

ProfileService::ProfileService(
    AuthManager& authManager,
    UserManager& userManager
) : auth(authManager), users(userManager) {
}

// View the profile of the currently authenticated user
bool ProfileService::getMyProfile(
    const string& token,
    string& name,
    string& email,
    string& role
) {
    int userId;
    string sessionName;
    string sessionRole;

    // Verify the session and retrieve the authenticated user's ID
    if (!auth.getUser(token, userId, sessionName, sessionRole)) {
        return false;
    }

    // Retrieve only that user's profile
    return users.getUserProfile(userId, name, email, role);
}

// Update the profile of the currently authenticated user
bool ProfileService::updateMyProfile(
    const string& token,
    const string& name,
    const string& email
) {
    int userId;
    string sessionName;
    string sessionRole;

    // Verify the session and retrieve the authenticated user's ID
    if (!auth.getUser(token, userId, sessionName, sessionRole)) {
        return false;
    }

    // Update only that user's profile
    return users.updateUserProfile(userId, name, email);
}
