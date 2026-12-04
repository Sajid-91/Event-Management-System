#ifndef IDATABASE_H
#define IDATABASE_H

#include <string>
#include <vector>

class IDatabase {
public:
    virtual ~IDatabase() = default;

    virtual bool isConnected() = 0;

    virtual bool execute(const std::string& query) = 0;

    virtual std::vector<std::vector<std::string>>
    retrieve(const std::string& query) = 0;

    virtual std::string getLastError() = 0;
};

#endif
