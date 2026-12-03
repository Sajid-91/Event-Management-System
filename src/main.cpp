#include <iostream>
#include "Database.h"

using namespace std;

int main() {

    Database db;

    if (db.connect()) {
        cout << "Connection test successful!" << endl;
    }
    else {
        cout << "Connection test failed!" << endl;
    }

    return 0;
}
