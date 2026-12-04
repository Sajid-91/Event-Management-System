#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include "Database.h"
#include "PasswordHashingStrategy.h"
#include <string>

class UserManager {
private:
    Database& db;

    SodiumPasswordHashingStrategy defaultStrategy;
    PasswordHashingStrategy* hashingStrategy;

public:
    UserManager(
        Database& database,
        PasswordHashingStrategy* strategy = nullptr
    );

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

    bool getUserProfile(
        int userId,
        std::string& name,
        std::string& email,
        std::string& role
    );

    bool updateUserProfile(
        int userId,
        const std::string& name,
        const std::string& email
    );
};

#endif
