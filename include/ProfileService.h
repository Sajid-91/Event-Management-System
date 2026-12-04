
#ifndef PROFILE_SERVICE_H
#define PROFILE_SERVICE_H

#include "AuthManager.h"
#include "UserManager.h"
#include <string>

class ProfileService {
private:
    AuthManager& auth;
    UserManager& users;

public:
    ProfileService(AuthManager& authManager, UserManager& userManager);

    bool getMyProfile(
        const std::string& token,
        std::string& name,
        std::string& email,
        std::string& role
    );

    bool updateMyProfile(
        const std::string& token,
        const std::string& name,
        const std::string& email
    );
};

#endif
