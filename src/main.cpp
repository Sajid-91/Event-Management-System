#include <iostream>
#include "auth.h"
#include "events.h"

using namespace std;

void organizerMenu() {
    int choice;

    while (true) {
        cout << "\n===== ORGANIZER MENU =====\n";
        cout << "1. Add Event\n";
        cout << "2. View Events\n";
        cout << "3. View Event Details\n";
        cout << "4. Update Event\n";
        cout << "5. Delete Event\n";
        cout << "6. Logout\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            addEvent();
        }
        else if (choice == 2) {
            viewEvents();
        }
        else if (choice == 3) {
            viewEventDetails();
        }
        else if (choice == 4) {
            updateEvent();
        }
        else if (choice == 5) {
            deleteEvent();
        }
        else if (choice == 6) {
            cout << "Logged out." << endl;
            break;
        }
        else {
            cout << "Invalid choice." << endl;
        }
    }
}

int main() {
    cout << "====================================\n";
    cout << "       EVENT MANAGEMENT SYSTEM\n";
    cout << "====================================\n";

    string role = login();

    if (role == "organizer") {
        organizerMenu();
    }
    else if (role == "participant") {
        cout << "\nParticipant features will be added by Member 2.\n";
    }
    else {
        cout << "Login failed." << endl;
    }

    return 0;
}
