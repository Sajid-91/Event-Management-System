#ifndef MARIADB_ADAPTER_H
#define MARIADB_ADAPTER_H

#include "IDatabase.h"
#include "Database.h"

#include <vector>
#include <string>

class MariaDBAdapter : public IDatabase {
private:
    Database& db;

public:
    explicit MariaDBAdapter(Database& database);

    bool isConnected() override;

    bool execute(const std::string& query) override;

    std::vector<std::vector<std::string>>
    retrieve(const std::string& query) override;

    std::string getLastError() override;
};

#endif
