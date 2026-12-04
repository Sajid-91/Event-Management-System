#include "MariaDBAdapter.h"
#include <mysql.h>

MariaDBAdapter::MariaDBAdapter(Database& database)
    : db(database) {
}

bool MariaDBAdapter::isConnected() {
    return db.isConnected();
}

bool MariaDBAdapter::execute(const std::string& query) {

    if (!db.isConnected()) {
        return false;
    }

    return mysql_query(
        db.getConnection(),
        query.c_str()
    ) == 0;
}

std::vector<std::vector<std::string>>
MariaDBAdapter::retrieve(const std::string& query) {

    std::vector<std::vector<std::string>> rows;

    if (!db.isConnected()) {
        return rows;
    }

    MYSQL* connection = db.getConnection();

    if (mysql_query(connection, query.c_str()) != 0) {
        return rows;
    }

    MYSQL_RES* result = mysql_store_result(connection);

    if (result == nullptr) {
        return rows;
    }

    MYSQL_ROW row;

    while ((row = mysql_fetch_row(result))) {

        unsigned long* lengths = mysql_fetch_lengths(result);

        std::vector<std::string> currentRow;

        for (unsigned int i = 0; i < mysql_num_fields(result); i++) {

            if (row[i] == nullptr) {
                currentRow.push_back("");
            } else {
                currentRow.emplace_back(row[i], lengths[i]);
            }
        }

        rows.push_back(currentRow);
    }

    mysql_free_result(result);

    return rows;
}

std::string MariaDBAdapter::getLastError() {

    if (!db.isConnected()) {
        return "Database is not connected!";
    }

    return mysql_error(db.getConnection());
}
