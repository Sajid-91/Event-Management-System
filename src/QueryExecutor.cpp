#include "QueryExecutor.h"
#include <iostream>

using namespace std;

QueryExecutor::QueryExecutor(IDatabase& database)
    : db(database) {
}

// Execute general SQL queries
bool QueryExecutor::executeQuery(const string& query) {

    if (!db.isConnected()) {
        cout << "Database is not connected!" << endl;
        return false;
    }

    if (!db.execute(query)) {
        cout << "SQL Query Failed: "
             << db.getLastError() << endl;
        return false;
    }

    cout << "SQL Query Executed Successfully!" << endl;
    return true;
}

// Insert data into database
bool QueryExecutor::insertData(const string& query) {

    if (!db.isConnected()) {
        cout << "Database is not connected!" << endl;
        return false;
    }

    if (!db.execute(query)) {
        cout << "Data insertion failed: "
             << db.getLastError() << endl;
        return false;
    }

    cout << "Data inserted successfully!" << endl;
    return true;
}

// Retrieve data from database
void QueryExecutor::retrieveData(const string& query) {

    if (!db.isConnected()) {
        cout << "Database is not connected!" << endl;
        return;
    }

    vector<vector<string>> rows = db.retrieve(query);

    if (rows.empty()) {
        cout << "No result returned: "
             << db.getLastError() << endl;
        return;
    }

    for (const auto& row : rows) {

        if (row.size() >= 2) {
            cout << "ID: " << row[0]
                 << " | Message: " << row[1] << endl;
        }
    }
}
