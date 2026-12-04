#ifndef QUERY_EXECUTOR_H
#define QUERY_EXECUTOR_H

#include "Database.h"
#include <string>

class QueryExecutor {
private:
    Database& db;

public:
    QueryExecutor(Database& database);

    bool executeQuery(const std::string& query);
    bool insertData(const std::string& query);
    void retrieveData(const std::string& query);
};

#endif
