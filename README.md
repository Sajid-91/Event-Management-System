# Campus Event Management System

A console-based Campus Event Management System developed in C++17 with MariaDB for the CSE 3206 Software Engineering Sessional project at Rajshahi University of Engineering & Technology (RUET).

## Technologies Used

- C++17
- MariaDB
- MariaDB Connector/C
- CMake
- libsodium for password hashing
- Git and GitHub
- GitHub Actions for CI/CD
- Jira for project management

## Main Features

### User Management
- User registration
- User login
- Secure password hashing
- User authentication
- Role-based access
- View and update user profiles

### Event Management
- Create events
- View events
- Update event information
- Delete events

### Event Registration
- Register for events
- Cancel event registration
- View registered participants

### Database Management
- MariaDB database connectivity
- Persistent data storage
- SQL query execution

### Testing
- Separate test programs for application modules
- Unit and integration testing
- Input validation testing

## Project Structure

```text
Campus_Event_Management/
├── .github/
│   └── workflows/
│       └── cmake.yml
├── database/
│   └── schema.sql
├── docs/
├── include/
├── src/
├── tests/
├── CMakeLists.txt
└── README.md
```

## Requirements

- C++17 compatible compiler
- CMake 3.16 or later
- MariaDB Server
- MariaDB Connector/C
- libsodium
- pkg-config

## Database Setup

1. Start the MariaDB/MySQL service.
2. Create the database named `campus_event_management`.
3. Execute the SQL script:

```bash
mysql -u root campus_event_management < database/schema.sql
```

## Build Instructions

Configure the project:

```bash
cmake -S . -B build
```

Build the application:

```bash
cmake --build build --parallel 2
```

Run the application:

```bash
./build/campus_event_management.exe
```

## Testing

The project contains separate test executables for different modules, including:

- Password hashing
- User registration and login
- Authentication
- User profiles
- Input validation
- Event creation, viewing, updating and deletion
- Event registration

## Continuous Integration

GitHub Actions is configured to automatically configure and build the C++ project when changes are pushed to the main branch or a pull request targets main.

Workflow file:

`.github/workflows/cmake.yml`

## Project Management

Jira is used to organize development tasks and track project progress.

Git and GitHub are used for source code management and collaboration.

## Development Model

Incremental Software Development Model.

The system is developed in smaller functional increments, with individual modules implemented and integrated progressively.

## Repository

GitHub: https://github.com/Sajid-91/Event-Management-System
