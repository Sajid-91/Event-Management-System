
#include <iostream>
#include <string>
#include <limits>

#include "Database.h"
#include "UserManager.h"
#include "AuthManager.h"
#include "ProfileService.h"
#include "EventManager.h"
#include "RegistrationManager.h"

using namespace std;

int getChoice() {
    int choice;

    while (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a valid number: ";
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

string getText(string message) {
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

void showProfile(
    const string& token,
    ProfileService& profiles
) {
    string name, email, role;

    if (profiles.getMyProfile(token, name, email, role)) {
        cout << "\nName: " << name;
        cout << "\nEmail: " << email;
        cout << "\nRole: " << role << endl;
    }
}

void updateProfile(
    const string& token,
    ProfileService& profiles
) {
    string name = getText("New Name: ");
    string email = getText("New Email: ");

    profiles.updateMyProfile(token, name, email);
}

void participantMenu(
    int userId,
    const string& token,
    AuthManager& auth,
    ProfileService& profiles,
    EventManager& events,
    RegistrationManager& registrations
) {
    int choice;

    do {
        cout << "\n========== PARTICIPANT MENU ==========\n";
        cout << "1. View All Events\n";
        cout << "2. View Event Details\n";
        cout << "3. Register for Event\n";
        cout << "4. Cancel Registration\n";
        cout << "5. View Profile\n";
        cout << "6. Update Profile\n";
        cout << "0. Logout\n";
        cout << "Choice: ";

        choice = getChoice();

        int eventId;

        switch (choice) {
        case 1:
            events.listAllEvents();
            break;

        case 2:
            cout << "Event ID: ";
            eventId = getChoice();
            events.viewEvent(eventId);
            break;

        case 3:
            cout << "Event ID: ";
            eventId = getChoice();
            registrations.registerForEvent(userId, eventId);
            break;

        case 4:
            cout << "Event ID: ";
            eventId = getChoice();
            registrations.cancelRegistration(userId, eventId);
            break;

        case 5:
            showProfile(token, profiles);
            break;

        case 6:
            updateProfile(token, profiles);
            break;

        case 0:
            auth.logout(token);
            cout << "Logged out successfully!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}

void organizerMenu(
    int userId,
    const string& token,
    AuthManager& auth,
    ProfileService& profiles,
    EventManager& events,
    RegistrationManager& registrations
) {
    int choice;

    do {
        cout << "\n========== ORGANIZER MENU ==========\n";
        cout << "1. View All Events\n";
        cout << "2. View Event Details\n";
        cout << "3. Create Event\n";
        cout << "4. Update Event\n";
        cout << "5. Delete Event\n";
        cout << "6. View Participants\n";
        cout << "7. View Profile\n";
        cout << "8. Update Profile\n";
        cout << "0. Logout\n";
        cout << "Choice: ";

        choice = getChoice();

        int eventId;
        string title, description, date, venue;

        switch (choice) {
        case 1:
            events.listAllEvents();
            break;

        case 2:
            cout << "Event ID: ";
            eventId = getChoice();
            events.viewEvent(eventId);
            break;

        case 3:
            title = getText("Event Title: ");
            description = getText("Description: ");
            date = getText("Date (YYYY-MM-DD HH:MM:SS): ");
            venue = getText("Venue: ");

            events.createEvent(
                title, description, date, venue, userId
            );
            break;

        case 4:
            cout << "Event ID: ";
            eventId = getChoice();

            title = getText("New Title: ");
            description = getText("New Description: ");
            date = getText("New Date (YYYY-MM-DD HH:MM:SS): ");
            venue = getText("New Venue: ");

            events.updateEvent(
                eventId, title, description, date, venue, userId
            );
            break;

        case 5:
            cout << "Event ID: ";
            eventId = getChoice();
            events.deleteEvent(eventId, userId);
            break;

        case 6:
            cout << "Event ID: ";
            eventId = getChoice();
            registrations.viewParticipants(eventId);
            break;

        case 7:
            showProfile(token, profiles);
            break;

        case 8:
            updateProfile(token, profiles);
            break;

        case 0:
            auth.logout(token);
            cout << "Logged out successfully!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}

int main() {
    Database& db = Database::getInstance();

    if (!db.connect()) {
        cout << "Database connection failed!\n";
        return 1;
    }

    UserManager users(db);
    AuthManager auth;
    ProfileService profiles(auth, users);
    EventManager events(db);
    RegistrationManager registrations(db);

    int choice;

    do {
        cout << "\n====================================\n";
        cout << "  CAMPUS EVENT MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "0. Exit\n";
        cout << "Choice: ";

        choice = getChoice();

        if (choice == 1) {
            string name = getText("Name: ");
            string email = getText("Email: ");
            string password = getText("Password: ");

            cout << "\n1. Participant\n";
            cout << "2. Organizer\n";
            cout << "Select Role: ";

            int roleChoice = getChoice();
            string role;

            if (roleChoice == 1) {
                role = "participant";
            }
            else if (roleChoice == 2) {
                role = "organizer";
            }
            else {
                cout << "Invalid role!\n";
                continue;
            }

            users.registerUser(name, email, password, role);
        }
        else if (choice == 2) {
            string email = getText("Email: ");
            string password = getText("Password: ");

            int userId;
            string name, role;

            if (users.loginUser(
                email, password, userId, name, role
            )) {
                string token = auth.createSession(
                    userId, name, role
                );

                cout << "\nWelcome, " << name << "!\n";

                if (auth.hasRole(token, "organizer")) {
                    organizerMenu(
                        userId, token, auth,
                        profiles, events, registrations
                    );
                }
                else if (auth.hasRole(token, "participant")) {
                    participantMenu(
                        userId, token, auth,
                        profiles, events, registrations
                    );
                }
                else {
                    auth.logout(token);
                    cout << "Invalid user role!\n";
                }
            }
        }
        else if (choice == 0) {
            cout << "Thank you for using Campus Event Management System!\n";
        }
        else {
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
