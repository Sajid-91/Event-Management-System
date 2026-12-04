
#include "QueryExecutor.h"
#include <iostream>
#include <mysql.h>

using namespace std;

QueryExecutor::QueryExecutor(Database& database)
    : db(database) {
}

// Execute general SQL queries
bool QueryExecutor::executeQuery(const string& query) {

    if (!db.isConnected()) {
        cout << "Database is not connected!" << endl;
        return false;
    }

    if (mysql_query(db.connection, query.c_str()) != 0) {
        cout << "SQL Query Failed: "
             << mysql_error(db.connection) << endl;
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

    if (mysql_query(db.connection, query.c_str()) != 0) {
        cout << "Data insertion failed: "
             << mysql_error(db.connection) << endl;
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

    if (mysql_query(db.connection, query.c_str()) != 0) {
        cout << "Data retrieval failed: "
             << mysql_error(db.connection) << endl;
        return;
    }

    MYSQL_RES* result = mysql_store_result(db.connection);

    if (result == nullptr) {
        cout << "No result returned: "
             << mysql_error(db.connection) << endl;
        return;
    }

    MYSQL_ROW row;

    while ((row = mysql_fetch_row(result))) {

        cout << "ID: " << row[0]
             << " | Message: " << row[1] << endl;
    }

    mysql_free_result(result);
}

