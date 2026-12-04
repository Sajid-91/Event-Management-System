#include <iostream>
#include "Database.h"
#include "QueryExecutor.h"

using namespace std;

int main() {

    Database db;

    if (!db.connect()) {
        cout << "Connection test failed!" << endl;
        return 1;
    }

    QueryExecutor executor(db);

    // Test 1: Create table
    cout << "\nTest 1: Creating Table" << endl;

    string createTable =
        "CREATE TABLE IF NOT EXISTS query_test ("
        "id INT AUTO_INCREMENT PRIMARY KEY, "
        "message VARCHAR(100)"
        ")";

    executor.executeQuery(createTable);

    // Test 2: Insert first record
    cout << "\nTest 2: Inserting First Record" << endl;

    string insertQuery1 =
        "INSERT INTO query_test (message) "
        "VALUES ('SQL Test Record 1')";

    executor.insertData(insertQuery1);

    // Test 3: Insert second record
    cout << "\nTest 3: Inserting Second Record" << endl;

    string insertQuery2 =
        "INSERT INTO query_test (message) "
        "VALUES ('SQL Test Record 2')";

    executor.insertData(insertQuery2);

    // Test 4: Retrieve records
    cout << "\nTest 4: Retrieving Records" << endl;

    string selectQuery =
        "SELECT id, message FROM query_test";

    executor.retrieveData(selectQuery);

    // Test 5: Invalid SQL query
    cout << "\nTest 5: Testing Invalid SQL Query" << endl;

    string invalidQuery =
        "SELECT * FROM invalid_table";

    executor.executeQuery(invalidQuery);

    cout << "\nAll SQL operation tests completed." << endl;

    return 0;
}
