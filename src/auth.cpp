#include "auth.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

string login() {
    string username;
    string password;

    cout << "Enter username: ";
    cin >> username;

    cout << "Enter password: ";
    cin >> password;

    ifstream file("data/users.csv");

    string line;
    getline(file, line); // Skip header

    while (getline(file, line)) {
        stringstream ss(line);

        string fileUsername;
        string filePassword;
        string role;

        getline(ss, fileUsername, ',');
        getline(ss, filePassword, ',');
        getline(ss, role, ',');

        if (fileUsername == username && filePassword == password) {
            cout << "Login successful!" << endl;
            return role;
        }
    }

    cout << "Wrong username or password." << endl;
    return "";
}
