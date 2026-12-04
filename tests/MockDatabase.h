#ifndef MOCK_DATABASE_H
#define MOCK_DATABASE_H

#include "IDatabase.h"
#include <vector>
#include <string>

class MockDatabase : public IDatabase {
public:
    bool connected = true;
    bool executionResult = true;

    int executeCallCount = 0;

    std::string lastQuery;
    std::string errorMessage = "Mock database error";

    std::vector<std::vector<std::string>> mockRows;

    bool isConnected() override {
        return connected;
    }

    bool execute(const std::string& query) override {
        executeCallCount++;
        lastQuery = query;
        return executionResult;
    }

    std::vector<std::vector<std::string>>
    retrieve(const std::string& query) override {
        lastQuery = query;
        return mockRows;
    }

    std::string getLastError() override {
        return errorMessage;
    }
};

#endif
