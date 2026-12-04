#include "QueryExecutor.h"
#include "MockDatabase.h"

#include <iostream>
#include <sstream>

using namespace std;

int main() {

    int passed = 0;
    int failed = 0;

    auto test = [&](const string& description, bool result) {
        cout << description << ": "
             << (result ? "Passed!" : "Failed!") << endl;

        if (result) {
            passed++;
        } else {
            failed++;
        }
    };

    cout << "\n========== MOCK DATABASE TESTS ==========\n";

    // Test 1: Successful query execution
    {
        MockDatabase mockDB;
        QueryExecutor executor(mockDB);

        bool result = executor.executeQuery("SELECT * FROM users");

        test("Successful query execution",
             result &&
             mockDB.executeCallCount == 1 &&
             mockDB.lastQuery == "SELECT * FROM users");
    }

    // Test 2: Disconnected database
    {
        MockDatabase mockDB;
        mockDB.connected = false;

        QueryExecutor executor(mockDB);

        bool result = executor.executeQuery("SELECT * FROM users");

        test("Disconnected database handling",
             !result &&
             mockDB.executeCallCount == 0);
    }

    // Test 3: Failed query execution
    {
        MockDatabase mockDB;
        mockDB.executionResult = false;

        QueryExecutor executor(mockDB);

        bool result = executor.executeQuery("INVALID SQL");

        test("Failed query handling",
             !result &&
             mockDB.executeCallCount == 1);
    }

    // Test 4: Successful data insertion
    {
        MockDatabase mockDB;
        QueryExecutor executor(mockDB);

        bool result = executor.insertData(
            "INSERT INTO users VALUES (1)"
        );

        test("Successful data insertion",
             result &&
             mockDB.lastQuery == "INSERT INTO users VALUES (1)");
    }

    // Test 5: Data retrieval
    {
        MockDatabase mockDB;

        mockDB.mockRows = {
            {"1", "Campus Event"},
            {"2", "Programming Contest"}
        };

        QueryExecutor executor(mockDB);

        ostringstream output;
        streambuf* originalOutput = cout.rdbuf(output.rdbuf());

        executor.retrieveData("SELECT * FROM events");

        cout.rdbuf(originalOutput);

        test("Mock data retrieval",
             output.str().find("Campus Event") != string::npos &&
             output.str().find("Programming Contest") != string::npos);
    }

    cout << "\n========== TEST SUMMARY ==========\n";
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    return failed == 0 ? 0 : 1;
}
