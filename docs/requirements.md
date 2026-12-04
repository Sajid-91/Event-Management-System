# Campus Event Management System Requirements

## 1. Functional Requirements

1. The system shall allow users to register with their name, email, password and role.
2. The system shall allow registered users to log in.
3. The system shall securely store hashed passwords.
4. The system shall authenticate users and manage login sessions.
5. The system shall provide role-based access.
6. Users shall be able to view and update their profiles.
7. Organizers shall be able to create events.
8. Users shall be able to view available events.
9. Organizers shall be able to update and delete events.
10. Users shall be able to register for events.
11. Users shall be able to cancel event registrations.
12. Organizers shall be able to view registered participants.
13. The system shall store application data in a MariaDB database.

## 2. Non-Functional Requirements

1. Security: Passwords shall be stored using secure password hashing.
2. Reliability: The system shall handle database connection and query failures.
3. Usability: The console interface shall provide understandable menus and messages.
4. Maintainability: The application shall use separate classes and modules.
5. Portability: The project shall support a C++17-compatible development environment.
6. Performance: Common operations should complete without unnecessary delays.
7. Data integrity: Database operations shall preserve consistent application data.

## 3. Main Actors

- Student/User: Registers, logs in, views events and manages event registrations.
- Organizer: Manages events and views participants.

## 4. Main Use Cases

| Actor | Use case |
|---|---|
| Student/User | Register account |
| Student/User | Log in |
| Student/User | View and update profile |
| Student/User | View events |
| Student/User | Register for event |
| Student/User | Cancel registration |
| Organizer | Create event |
| Organizer | Update event |
| Organizer | Delete event |
| Organizer | View participants |

## 5. Development Model

The project follows the Incremental Software Development Model. Features are developed, tested and integrated in smaller increments.
