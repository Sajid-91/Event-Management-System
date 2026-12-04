#include <iostream>
#include "PasswordHasher.h"

using namespace std;

int main() {

    string password = "TestPassword123";


    // Test 1: Generate password hash
    cout << "Test 1: Password Hashing" << endl;

    string hashedPassword = PasswordHasher::hashPassword(password);

    cout << "Password hash generated successfully!" << endl;

    // Test 2: Verify correct password
    cout << "\nTest 2: Correct Password Verification" << endl;

    if (PasswordHasher::verifyPassword(password, hashedPassword)) {
        cout << "Correct password accepted!" << endl;
    } else {
        cout << "Test failed!" << endl;
    }

    // Test 3: Verify incorrect password
    cout << "\nTest 3: Incorrect Password Verification" << endl;

    if (!PasswordHasher::verifyPassword("WrongPassword", hashedPassword)) {
        cout << "Incorrect password rejected!" << endl;
    } else {
        cout << "Test failed!" << endl;
    }

    // Test 4: Check that hash differs from original password
    cout << "\nTest 4: Password Storage Check" << endl;

    if (hashedPassword != password) {
        cout << "Password is stored as a hash, not plain text!" << endl;
    } else {
        cout << "Test failed!" << endl;
    }

    return 0;
}
