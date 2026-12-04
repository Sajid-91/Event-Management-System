#include "Database.h"
#include <iostream>

using namespace std;

Database::Database() {
    connection = mysql_init(nullptr);
}

Database::~Database() {
    disconnect();
}

// Singleton: returns the one shared Database instance
Database& Database::getInstance() {
    static Database instance;
    return instance;
}

bool Database::connect() {
    if (connection == nullptr) {
        cout << "Database initialization failed!" << endl;
        return false;
    }

    my_bool ssl_enforce = 0;
    my_bool verify_server_cert = 0;

    mysql_options(connection, MYSQL_OPT_SSL_ENFORCE, &ssl_enforce);
    mysql_options(connection, MYSQL_OPT_SSL_VERIFY_SERVER_CERT,
                  &verify_server_cert);

    if (mysql_real_connect(
            connection,
            "localhost",
            "root",
            "",
            "campus_event_management",
            3306,
            nullptr,
            0
        ) == nullptr) {

        cout << "Database connection failed: "
             << mysql_error(connection) << endl;

        return false;
    }

    cout << "Database connected successfully!" << endl;
    return true;
}

void Database::disconnect() {
    if (connection != nullptr) {
        mysql_close(connection);
        connection = nullptr;
    }
}

bool Database::isConnected() {
    return connection != nullptr &&
           mysql_ping(connection) == 0;
}
