#ifndef DATABASE_H
#define DATABASE_H

#include <mysql.h>
#include <string>

class Database {
private:
    MYSQL* connection;

    friend class QueryExecutor;
    friend class UserManager;
    friend class EventManager;
    friend class RegistrationManager;

public:
    Database();
    ~Database();

    bool connect();
    void disconnect();

    bool isConnected();

    MYSQL* getConnection() {
        return connection;
    }
};

#endif
