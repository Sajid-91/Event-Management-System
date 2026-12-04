
#include "UserManager.h"
#include "PasswordHashingStrategy.h"
#include "InputValidator.h"

#include <mysql.h>
#include <iostream>
#include <cstring>
#include <exception>

using namespace std;

UserManager::UserManager(Database& database, PasswordHashingStrategy* strategy)
    : db(database), defaultStrategy(), hashingStrategy(strategy != nullptr ? strategy : &defaultStrategy) {
}

// ==========================================
// 1. USER REGISTRATION
// ==========================================

bool UserManager::registerUser(
    const string& name,
    const string& email,
    const string& password,
    const string& role
) {
    if (!db.isConnected()) {
        cout << "Database is not connected!" << endl;
        return false;
    }

    if (!InputValidator::isValidName(name)) {
        cout << "Invalid name!" << endl;
        return false;
    }

    if (!InputValidator::isValidEmail(email)) {
        cout << "Invalid email address!" << endl;
        return false;
    }

    if (!InputValidator::isValidPassword(password)) {
        cout << "Password must contain 8 to 128 characters!" << endl;
        return false;
    }

    if (!InputValidator::isValidRole(role)) {
        cout << "Invalid user role!" << endl;
        return false;
    }

    string passwordHash;

    try {
        passwordHash = hashingStrategy->hashPassword(password);
    }
    catch (const exception& error) {
        cerr << "Password hashing error: "
             << error.what() << endl;
        return false;
    }

    MYSQL_STMT* statement = mysql_stmt_init(db.connection);

    if (statement == nullptr) {
        cerr << "Failed to initialize SQL statement!" << endl;
        return false;
    }

    const char* query =
        "INSERT INTO users (name, email, password_hash, role) "
        "VALUES (?, ?, ?, ?)";

    if (mysql_stmt_prepare(statement, query, strlen(query)) != 0) {
        cerr << "SQL preparation failed: "
             << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return false;
    }

    MYSQL_BIND parameters[4] = {};

    unsigned long nameLength = name.length();
    unsigned long emailLength = email.length();
    unsigned long hashLength = passwordHash.length();
    unsigned long roleLength = role.length();

    parameters[0].buffer_type = MYSQL_TYPE_STRING;
    parameters[0].buffer = (void*)name.c_str();
    parameters[0].buffer_length = nameLength;
    parameters[0].length = &nameLength;

    parameters[1].buffer_type = MYSQL_TYPE_STRING;
    parameters[1].buffer = (void*)email.c_str();
    parameters[1].buffer_length = emailLength;
    parameters[1].length = &emailLength;

    parameters[2].buffer_type = MYSQL_TYPE_STRING;
    parameters[2].buffer = (void*)passwordHash.c_str();
    parameters[2].buffer_length = hashLength;
    parameters[2].length = &hashLength;

    parameters[3].buffer_type = MYSQL_TYPE_STRING;
    parameters[3].buffer = (void*)role.c_str();
    parameters[3].buffer_length = roleLength;
    parameters[3].length = &roleLength;

    if (mysql_stmt_bind_param(statement, parameters) != 0) {
        cerr << "Parameter binding failed: "
             << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return false;
    }

    if (mysql_stmt_execute(statement) != 0) {
        unsigned int errorCode = mysql_stmt_errno(statement);

        if (errorCode == 1062) {
            cout << "This email address is already registered!" << endl;
        } else {
            cerr << "User registration failed: "
                 << mysql_stmt_error(statement) << endl;
        }

        mysql_stmt_close(statement);
        return false;
    }

    mysql_stmt_close(statement);

    cout << "User registered successfully!" << endl;
    return true;
}

// ==========================================
// 2. USER LOGIN
// ==========================================

bool UserManager::loginUser(
    const string& email,
    const string& password,
    int& userId,
    string& name,
    string& role
) {
    if (!db.isConnected()) {
        cout << "Database is not connected!" << endl;
        return false;
    }

    if (!InputValidator::isValidEmail(email) ||
        password.empty() ||
        password.length() > 128) {
        cout << "Invalid login input!" << endl;
        return false;
    }

    MYSQL_STMT* statement = mysql_stmt_init(db.connection);

    if (statement == nullptr) {
        cerr << "Failed to initialize SQL statement!" << endl;
        return false;
    }

    const char* query =
        "SELECT user_id, name, password_hash, role "
        "FROM users WHERE email = ?";

    if (mysql_stmt_prepare(statement, query, strlen(query)) != 0) {
        cerr << "SQL preparation failed: "
             << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return false;
    }

    MYSQL_BIND parameter[1] = {};

    unsigned long emailLength = email.length();

    parameter[0].buffer_type = MYSQL_TYPE_STRING;
    parameter[0].buffer = (void*)email.c_str();
    parameter[0].buffer_length = emailLength;
    parameter[0].length = &emailLength;

    if (mysql_stmt_bind_param(statement, parameter) != 0) {
        cerr << "Parameter binding failed!" << endl;
        mysql_stmt_close(statement);
        return false;
    }

    if (mysql_stmt_execute(statement) != 0) {
        cerr << "Login query failed: "
             << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return false;
    }

    int foundUserId = 0;

    char foundName[101] = {};
    char storedHash[256] = {};
    char foundRole[20] = {};

    unsigned long nameLength = 0;
    unsigned long hashLength = 0;
    unsigned long roleLength = 0;

    MYSQL_BIND results[4] = {};

    results[0].buffer_type = MYSQL_TYPE_LONG;
    results[0].buffer = &foundUserId;

    results[1].buffer_type = MYSQL_TYPE_STRING;
    results[1].buffer = foundName;
    results[1].buffer_length = sizeof(foundName);
    results[1].length = &nameLength;

    results[2].buffer_type = MYSQL_TYPE_STRING;
    results[2].buffer = storedHash;
    results[2].buffer_length = sizeof(storedHash);
    results[2].length = &hashLength;

    results[3].buffer_type = MYSQL_TYPE_STRING;
    results[3].buffer = foundRole;
    results[3].buffer_length = sizeof(foundRole);
    results[3].length = &roleLength;

    if (mysql_stmt_bind_result(statement, results) != 0) {
        cerr << "Result binding failed!" << endl;
        mysql_stmt_close(statement);
        return false;
    }

    int fetchStatus = mysql_stmt_fetch(statement);

    if (fetchStatus == MYSQL_NO_DATA) {
        cout << "Invalid email or password!" << endl;
        mysql_stmt_close(statement);
        return false;
    }

    if (fetchStatus != 0) {
        cerr << "Failed to retrieve user information!" << endl;
        mysql_stmt_close(statement);
        return false;
    }

    mysql_stmt_close(statement);

    string hash(storedHash, hashLength);

    try {
        if (!hashingStrategy->verifyPassword(password, hash)) {
            cout << "Invalid email or password!" << endl;
            return false;
        }
    }
    catch (const exception& error) {
        cerr << "Password verification error: "
             << error.what() << endl;
        return false;
    }

    userId = foundUserId;
    name = string(foundName, nameLength);
    role = string(foundRole, roleLength);

    cout << "Login successful!" << endl;
    return true;
}

// ==========================================
// 3. VIEW USER PROFILE
// ==========================================

bool UserManager::getUserProfile(
    int userId,
    string& name,
    string& email,
    string& role
) {
    if (!db.isConnected()) {
        cout << "Database is not connected!" << endl;
        return false;
    }

    if (userId <= 0) {
        cout << "Invalid user ID!" << endl;
        return false;
    }

    MYSQL_STMT* statement = mysql_stmt_init(db.connection);

    if (statement == nullptr) {
        cerr << "Failed to initialize SQL statement!" << endl;
        return false;
    }

    const char* query =
        "SELECT name, email, role FROM users WHERE user_id = ?";

    if (mysql_stmt_prepare(statement, query, strlen(query)) != 0) {
        cerr << "SQL preparation failed: "
             << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return false;
    }

    MYSQL_BIND parameter[1] = {};

    parameter[0].buffer_type = MYSQL_TYPE_LONG;
    parameter[0].buffer = &userId;

    if (mysql_stmt_bind_param(statement, parameter) != 0 ||
        mysql_stmt_execute(statement) != 0) {
        cerr << "Profile query failed: "
             << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return false;
    }

    char foundName[101] = {};
    char foundEmail[151] = {};
    char foundRole[20] = {};

    unsigned long nameLength = 0;
    unsigned long emailLength = 0;
    unsigned long roleLength = 0;

    MYSQL_BIND results[3] = {};

    results[0].buffer_type = MYSQL_TYPE_STRING;
    results[0].buffer = foundName;
    results[0].buffer_length = sizeof(foundName);
    results[0].length = &nameLength;

    results[1].buffer_type = MYSQL_TYPE_STRING;
    results[1].buffer = foundEmail;
    results[1].buffer_length = sizeof(foundEmail);
    results[1].length = &emailLength;

    results[2].buffer_type = MYSQL_TYPE_STRING;
    results[2].buffer = foundRole;
    results[2].buffer_length = sizeof(foundRole);
    results[2].length = &roleLength;

    if (mysql_stmt_bind_result(statement, results) != 0) {
        cerr << "Result binding failed!" << endl;
        mysql_stmt_close(statement);
        return false;
    }

    int status = mysql_stmt_fetch(statement);

    if (status == MYSQL_NO_DATA) {
        cout << "User profile not found!" << endl;
        mysql_stmt_close(statement);
        return false;
    }

    if (status != 0) {
        cerr << "Failed to retrieve profile information!" << endl;
        mysql_stmt_close(statement);
        return false;
    }

    mysql_stmt_close(statement);

    name = string(foundName, nameLength);
    email = string(foundEmail, emailLength);
    role = string(foundRole, roleLength);

    return true;
}

// ==========================================
// 4. UPDATE USER PROFILE
// ==========================================

bool UserManager::updateUserProfile(
    int userId,
    const string& name,
    const string& email
) {
    if (!db.isConnected()) {
        cout << "Database is not connected!" << endl;
        return false;
    }

    if (userId <= 0 ||
        !InputValidator::isValidName(name) ||
        !InputValidator::isValidEmail(email)) {
        cout << "Invalid profile information!" << endl;
        return false;
    }

    MYSQL_STMT* statement = mysql_stmt_init(db.connection);

    if (statement == nullptr) {
        cerr << "Failed to initialize SQL statement!" << endl;
        return false;
    }

    const char* query =
        "UPDATE users SET name = ?, email = ? WHERE user_id = ?";

    if (mysql_stmt_prepare(statement, query, strlen(query)) != 0) {
        cerr << "SQL preparation failed: "
             << mysql_stmt_error(statement) << endl;
        mysql_stmt_close(statement);
        return false;
    }

    MYSQL_BIND parameters[3] = {};

    unsigned long nameLength = name.length();
    unsigned long emailLength = email.length();

    parameters[0].buffer_type = MYSQL_TYPE_STRING;
    parameters[0].buffer = (void*)name.c_str();
    parameters[0].buffer_length = nameLength;
    parameters[0].length = &nameLength;

    parameters[1].buffer_type = MYSQL_TYPE_STRING;
    parameters[1].buffer = (void*)email.c_str();
    parameters[1].buffer_length = emailLength;
    parameters[1].length = &emailLength;

    parameters[2].buffer_type = MYSQL_TYPE_LONG;
    parameters[2].buffer = &userId;

    if (mysql_stmt_bind_param(statement, parameters) != 0) {
        cerr << "Parameter binding failed!" << endl;
        mysql_stmt_close(statement);
        return false;
    }

    if (mysql_stmt_execute(statement) != 0) {
        unsigned int errorCode = mysql_stmt_errno(statement);

        if (errorCode == 1062) {
            cout << "This email address is already in use!" << endl;
        } else {
            cerr << "Profile update failed: "
                 << mysql_stmt_error(statement) << endl;
        }

        mysql_stmt_close(statement);
        return false;
    }

    mysql_stmt_close(statement);

    cout << "Profile updated successfully!" << endl;
    return true;
}
