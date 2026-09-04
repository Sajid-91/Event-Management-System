#include "events.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

struct Event {
    string id;
    string name;
    string date;
    string time;
    string venue;
    string description;
};

vector<Event> readEvents() {
    vector<Event> events;

    ifstream file("data/events.csv");

    string line;
    getline(file, line); // Skip header

    while (getline(file, line)) {
        stringstream ss(line);
        Event e;

        getline(ss, e.id, ',');
        getline(ss, e.name, ',');
        getline(ss, e.date, ',');
        getline(ss, e.time, ',');
        getline(ss, e.venue, ',');
        getline(ss, e.description, ',');

        events.push_back(e);
    }

    return events;
}

void saveEvents(const vector<Event>& events) {
    ofstream file("data/events.csv");

    file << "event_id,name,date,time,venue,description\n";

    for (const Event& e : events) {
        file << e.id << ","
             << e.name << ","
             << e.date << ","
             << e.time << ","
             << e.venue << ","
             << e.description << "\n";
    }
}

void addEvent() {
    vector<Event> events = readEvents();

    string newId;

    if (events.empty()) {
        newId = "1";
    } else {
        int lastId = stoi(events.back().id);
        newId = to_string(lastId + 1);
    }

    Event e;
    e.id = newId;

    cout << "Enter event name: ";
    cin.ignore();
    getline(cin, e.name);

    cout << "Enter date: ";
    getline(cin, e.date);

    cout << "Enter time: ";
    getline(cin, e.time);

    cout << "Enter venue: ";
    getline(cin, e.venue);

    cout << "Enter description: ";
    getline(cin, e.description);

    events.push_back(e);
    saveEvents(events);

    cout << "Event added successfully!" << endl;
}

void viewEvents() {
    vector<Event> events = readEvents();

    if (events.empty()) {
        cout << "No events found." << endl;
        return;
    }

    cout << "\n===== EVENT LIST =====\n";

    for (const Event& e : events) {
        cout << "ID: " << e.id << endl;
        cout << "Name: " << e.name << endl;
        cout << "Date: " << e.date << endl;
        cout << "Time: " << e.time << endl;
        cout << "Venue: " << e.venue << endl;
        cout << "----------------------\n";
    }
}

void viewEventDetails() {
    string id;
    cout << "Enter event ID: ";
    cin >> id;

    vector<Event> events = readEvents();

    for (const Event& e : events) {
        if (e.id == id) {
            cout << "\n===== EVENT DETAILS =====\n";
            cout << "ID: " << e.id << endl;
            cout << "Name: " << e.name << endl;
            cout << "Date: " << e.date << endl;
            cout << "Time: " << e.time << endl;
            cout << "Venue: " << e.venue << endl;
            cout << "Description: " << e.description << endl;
            return;
        }
    }

    cout << "Event not found." << endl;
}

void updateEvent() {
    string id;
    cout << "Enter event ID to update: ";
    cin >> id;

    vector<Event> events = readEvents();

    for (Event& e : events) {
        if (e.id == id) {
            cin.ignore();

            cout << "Enter new event name: ";
            getline(cin, e.name);

            cout << "Enter new date: ";
            getline(cin, e.date);

            cout << "Enter new time: ";
            getline(cin, e.time);

            cout << "Enter new venue: ";
            getline(cin, e.venue);

            cout << "Enter new description: ";
            getline(cin, e.description);

            saveEvents(events);

            cout << "Event updated successfully!" << endl;
            return;
        }
    }

    cout << "Event not found." << endl;
}

void deleteEvent() {
    string id;
    cout << "Enter event ID to delete: ";
    cin >> id;

    vector<Event> events = readEvents();
    vector<Event> newEvents;

    bool found = false;

    for (const Event& e : events) {
        if (e.id == id) {
            found = true;
        } else {
            newEvents.push_back(e);
        }
    }

    if (found) {
        saveEvents(newEvents);
        cout << "Event deleted successfully!" << endl;
    } else {
        cout << "Event not found." << endl;
    }
}
