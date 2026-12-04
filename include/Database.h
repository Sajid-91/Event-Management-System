#ifndef DATABASE_H
#define DATABASE_H

#include <mysql.h>
#include <string>

class Database {
private:
    MYSQL* connection;
    friend class QueryExecutor;

public:
    Database();
    ~Database();

    bool connect();
    void disconnect();

    bool isConnected();
};

#endif
