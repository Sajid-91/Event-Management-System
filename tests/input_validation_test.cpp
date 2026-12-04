
#include <iostream>
#include <string>
#include "InputValidator.h"

using namespace std;

int main() {
    int passed = 0;
    int failed = 0;

    auto test = [&](const string& description, bool result) {
        cout << description << ": "
             << (result ? "Passed!" : "Failed!") << endl;

        if (result) {
            passed++;
        } else {
            failed++;
        }
    };

    cout << "\n========== INPUT VALIDATION TESTS ==========\n";

    // Name validation
    test("Valid name",
         InputValidator::isValidName("Test Student"));

    test("Empty name",
         !InputValidator::isValidName(""));

    test("Whitespace-only name",
         !InputValidator::isValidName("     "));

    test("Name exceeding 100 characters",
         !InputValidator::isValidName(string(101, 'A')));

    // Email validation
    test("Valid email",
         InputValidator::isValidEmail("student@example.com"));

    test("Empty email",
         !InputValidator::isValidEmail(""));

    test("Email without @",
         !InputValidator::isValidEmail("studentexample.com"));

    test("Email without domain extension",
         !InputValidator::isValidEmail("student@example"));

    test("Email containing spaces",
         !InputValidator::isValidEmail("student @example.com"));

    test("Email exceeding 150 characters",
         !InputValidator::isValidEmail(
             string(140, 'a') + "@example.com"));

    // Password validation
    test("Password with 8 characters",
         InputValidator::isValidPassword("12345678"));

    test("Password with 128 characters",
         InputValidator::isValidPassword(string(128, 'A')));

    test("Password shorter than 8 characters",
         !InputValidator::isValidPassword("1234567"));

    test("Password longer than 128 characters",
         !InputValidator::isValidPassword(string(129, 'A')));

    test("Password containing null character",
         !InputValidator::isValidPassword(
             string("Valid") + '\0' + "Pass123"));

    // Role validation
    test("Organizer role",
         InputValidator::isValidRole("organizer"));

    test("Participant role",
         InputValidator::isValidRole("participant"));

    test("Invalid admin role",
         !InputValidator::isValidRole("admin"));

    cout << "\n========== TEST SUMMARY ==========\n";
    cout << "Passed: " << passed << endl;
    cout << "Failed: " << failed << endl;

    return failed == 0 ? 0 : 1;
}
