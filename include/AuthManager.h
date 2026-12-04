#ifndef AUTH_MANAGER_H
#define AUTH_MANAGER_H

#include <string>
#include <map>

class AuthManager {
private:
    struct Session {
        int userId;
        std::string name;
        std::string role;
    };

    std::map<std::string, Session> sessions;

public:
    std::string createSession(
        int userId,
        const std::string& name,
        const std::string& role
    );

    bool isAuthenticated(const std::string& token);

    bool getUser(
        const std::string& token,
        int& userId,
        std::string& name,
        std::string& role
    );

    bool logout(const std::string& token);

    bool hasRole(
        const std::string& token,
        const std::string& requiredRole
    );
};

#endif
