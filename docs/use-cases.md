# Campus Event Management System - Use Case Specification

## UC-01: User Registration

**Actor:** Student/User

**Precondition:** The user is not already registered.

**Main Flow:**
1. The user selects the registration option.
2. The system requests name, email, password and role.
3. The user provides the required information.
4. The system validates the input.
5. The password is securely hashed.
6. The system stores the account in MariaDB.
7. The system displays the registration result.

**Postcondition:** A new user account is stored if registration succeeds.

## UC-02: User Login

**Actor:** Student/User or Organizer

**Precondition:** The user has an existing account.

**Main Flow:**
1. The user selects login.
2. The system requests email and password.
3. The system verifies the credentials.
4. The system creates an authenticated session.
5. The system displays the appropriate user menu.

**Alternative Flow:** Invalid credentials result in an error message.

**Postcondition:** An authenticated session is created after successful login.

## UC-03: View and Update Profile

**Actor:** Authenticated User

**Precondition:** The user is logged in.

**Main Flow:**
1. The user selects the profile option.
2. The system verifies the session.
3. The system displays profile information.
4. The user may submit updated profile information.
5. The system validates and saves the changes.

**Postcondition:** The profile is displayed or updated.

## UC-04: Create Event

**Actor:** Organizer

**Precondition:** The organizer is authenticated and authorized.

**Main Flow:**
1. The organizer selects create event.
2. The system requests event information.
3. The organizer enters the details.
4. The system validates the information.
5. The system stores the event in MariaDB.
6. The system displays the result.

**Postcondition:** A new event is stored if creation succeeds.

## UC-05: View Events

**Actor:** Student/User or Organizer

**Precondition:** The application is available.

**Main Flow:**
1. The user selects view events.
2. The system retrieves event records.
3. The system displays available event information.

**Postcondition:** The user can view the retrieved events.

## UC-06: Update or Delete Event

**Actor:** Organizer

**Precondition:** The organizer is authenticated and authorized.

**Main Flow:**
1. The organizer selects an event.
2. The organizer chooses update or delete.
3. For update, the organizer provides revised information.
4. For delete, the organizer confirms the operation.
5. The system performs the requested database operation.
6. The system displays the result.

**Postcondition:** The selected event is updated or deleted if the operation succeeds.

## UC-07: Register for Event

**Actor:** Student/User

**Precondition:** The user is authenticated and the event is available.

**Main Flow:**
1. The user views available events.
2. The user selects an event.
3. The user requests registration.
4. The system processes the registration.
5. The system displays the result.

**Postcondition:** The registration is stored if successful.

## UC-08: Cancel Event Registration

**Actor:** Student/User

**Precondition:** The user has an existing registration.

**Main Flow:**
1. The user selects the registration cancellation option.
2. The system identifies the registration.
3. The system processes the cancellation.
4. The system displays the result.

**Postcondition:** The registration is cancelled if successful.

## UC-09: View Participants

**Actor:** Organizer

**Precondition:** The organizer is authenticated and authorized.

**Main Flow:**
1. The organizer selects an event.
2. The organizer requests the participant list.
3. The system retrieves registration records.
4. The system displays the participants.

**Postcondition:** The organizer can view the registered participants.

## Notes

These use cases describe the intended system behavior. Actual implementation and authorization details should be verified against the application source code.
