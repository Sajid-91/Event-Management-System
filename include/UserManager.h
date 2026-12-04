
#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include "Database.h"
#include <string>

class UserManager {
private:
    Database& db;

public:
    UserManager(Database& database);

    bool registerUser(
        const std::string& name,
        const std::string& email,
        const std::string& password,
        const std::string& role
    );

    bool loginUser(
        const std::string& email,
        const std::string& password,
        int& userId,
        std::string& name,
        std::string& role
    );

    // View user profile
    bool getUserProfile(
        int userId,
        std::string& name,
        std::string& email,
        std::string& role
    );

    // Update user profile
    bool updateUserProfile(
        int userId,
        const std::string& name,
        const std::string& email
    );
};

#endif
