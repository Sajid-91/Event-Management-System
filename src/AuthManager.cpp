
#include "AuthManager.h"
#include <sodium.h>
#include <sstream>
#include <iomanip>

using namespace std;

// Create a new session
string AuthManager::createSession(
    int userId,
    const string& name,
    const string& role
) {
    if (sodium_init() < 0) {
        return "";
    }

    unsigned char randomBytes[32];

    // Generate 32 cryptographically secure random bytes
    randombytes_buf(randomBytes, sizeof(randomBytes));

    stringstream tokenStream;

    for (int i = 0; i < 32; i++) {
        tokenStream << hex
                    << setw(2)
                    << setfill('0')
                    << static_cast<int>(randomBytes[i]);
    }

    string token = tokenStream.str();

    Session newSession;
    newSession.userId = userId;
    newSession.name = name;
    newSession.role = role;

    sessions[token] = newSession;

    return token;
}

// Check authentication
bool AuthManager::isAuthenticated(const string& token) {
    return sessions.find(token) != sessions.end();
}

// Get authenticated user information
bool AuthManager::getUser(
    const string& token,
    int& userId,
    string& name,
    string& role
) {
    auto it = sessions.find(token);

    if (it == sessions.end()) {
        return false;
    }

    userId = it->second.userId;
    name = it->second.name;
    role = it->second.role;

    return true;
}

// Logout
bool AuthManager::logout(const string& token) {
    return sessions.erase(token) > 0;
}

// Check user role
bool AuthManager::hasRole(
    const string& token,
    const string& requiredRole
) {
    auto it = sessions.find(token);

    if (it == sessions.end()) {
        return false;
    }

    return it->second.role == requiredRole;
}
