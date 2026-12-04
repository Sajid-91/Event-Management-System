#ifndef QUERY_EXECUTOR_H
#define QUERY_EXECUTOR_H

#include "IDatabase.h"
#include <string>

class QueryExecutor {
private:
    IDatabase& db;

public:
    explicit QueryExecutor(IDatabase& database);

    bool executeQuery(const std::string& query);

    bool insertData(const std::string& query);

    void retrieveData(const std::string& query);
};

#endif
