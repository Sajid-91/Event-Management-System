# Event Management System

A beginner-friendly console-based Event Management System written in C++.

## Team
- Team size: 2 members
- Member 1: Login + Event Management
- Member 2: Registration + Participant Management

## Branches
```text
main
├── member1-event
└── member2-registration
```

There is NO third-member branch.

## Member 1
Member 1 completes:
- Login
- Add Event
- View Events
- View Event Details
- Update Event
- Delete Event
- Organizer menu
- Event data

Member 1 branch:
`member1-event`

## Member 2
Member 2 will later complete:
- Event Registration
- View Participants
- Participant menu
- Registration data

Member 2 branch:
`member2-registration`

The following Member 2 files are intentionally blank for now:
- `src/registration.cpp`
- `src/registration.h`
- `data/registrations.csv`

## C++ Compiler

Using g++:

```bash
g++ src/main.cpp src/auth.cpp src/events.cpp -o event_system
```

Run:

```bash
./event_system
```

On Windows Git Bash, this also works:

```bash
./event_system.exe
```

## Login
Organizer:
- Username: admin
- Password: 1234

Participant:
- Username: student
- Password: 1234

Participant features are reserved for Member 2.
