#ifndef DATABASE_H
#define DATABASE_H

#include <mysql.h>
#include <string>

class Database {
private:
    MYSQL* connection;

    Database();

    friend class QueryExecutor;
    friend class UserManager;
    friend class EventManager;
    friend class RegistrationManager;

public:
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    static Database& getInstance();

    bool connect();
    void disconnect();
    bool isConnected();

    MYSQL* getConnection() {
        return connection;
    }
};

#endif
