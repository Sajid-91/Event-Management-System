
# Event Management Database Schema

## 1. Overview

The Campus Event Management System uses MariaDB.
The existing database is named `campus_event_management`.

The database already contains the tables required for
event management and event registration.

No additional tables are required for the initial
Event Management Module.

## 2. Events Table

Table name: `events`

| Column | Data Type | Constraint | Description |
|---|---|---|---|
| event_id | INT | Primary Key, AUTO_INCREMENT | Unique event ID |
| title | VARCHAR(150) | NOT NULL | Event title |
| description | TEXT | NULL | Event description |
| event_date | DATETIME | NOT NULL | Event date and time |
| venue | VARCHAR(150) | NOT NULL | Event venue |
| organizer_id | INT | Foreign Key, NOT NULL | Organizer's user ID |
| created_at | TIMESTAMP | DEFAULT CURRENT_TIMESTAMP | Creation time |

Foreign key:

`events.organizer_id` references `users.user_id`.

## 3. Registrations Table

Table name: `registrations`

| Column | Data Type | Constraint | Description |
|---|---|---|---|
| registration_id | INT | Primary Key, AUTO_INCREMENT | Unique registration ID |
| user_id | INT | Foreign Key, NOT NULL | Participant's user ID |
| event_id | INT | Foreign Key, NOT NULL | Selected event ID |
| registration_date | TIMESTAMP | DEFAULT CURRENT_TIMESTAMP | Registration time |

Foreign keys:

- `registrations.user_id` references `users.user_id`.
- `registrations.event_id` references `events.event_id`.

## 4. Indexes and Constraints

### Events

- Primary key on `event_id`.
- Index on `organizer_id`.

### Registrations

- Primary key on `registration_id`.
- Composite unique index on `(user_id, event_id)`.
- Index on `event_id`.

The composite unique index prevents the same user
from registering for the same event more than once.

## 5. Relationships

- One user can organize multiple events.
- One event belongs to one organizer.
- One user can register for multiple events.
- One event can have multiple registrations.
- Each registration belongs to one user and one event.

## 6. Verification

The following database commands were executed:

```sql
SHOW TABLES;
DESCRIBE users;
DESCRIBE events;
DESCRIBE registrations;
SHOW CREATE TABLE events;
SHOW CREATE TABLE registrations;
SHOW INDEX FROM events;
SHOW INDEX FROM registrations;
```

The existing tables, indexes, and foreign-key
relationships were verified.

Both `events` and `registrations` contained no
records during the initial inspection.

## 7. Conclusion

The existing database schema provides the required
foundation for the Event Management Module.

No schema modifications were necessary during this
design task.
