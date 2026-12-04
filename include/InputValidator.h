
#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include <string>
#include <cctype>

class InputValidator {
public:

    static bool isValidName(const std::string& name) {
        if (name.empty() || name.length() > 100) {
            return false;
        }

        bool hasVisibleCharacter = false;

        for (unsigned char ch : name) {
            if (std::iscntrl(ch)) {
                return false;
            }

            if (!std::isspace(ch)) {
                hasVisibleCharacter = true;
            }
        }

        return hasVisibleCharacter;
    }

    static bool isValidEmail(const std::string& email) {
        if (email.empty() || email.length() > 150) {
            return false;
        }

        size_t at = email.find('@');

        if (at == std::string::npos ||
            at == 0 ||
            at != email.rfind('@') ||
            at == email.length() - 1) {
            return false;
        }

        size_t dot = email.find('.', at + 1);

        if (dot == std::string::npos ||
            dot == at + 1 ||
            dot == email.length() - 1) {
            return false;
        }

        for (unsigned char ch : email) {
            if (std::isspace(ch) || std::iscntrl(ch)) {
                return false;
            }
        }

        return true;
    }

    static bool isValidPassword(const std::string& password) {
        return password.length() >= 8 &&
               password.length() <= 128 &&
               password.find('\0') == std::string::npos;
    }

    static bool isValidRole(const std::string& role) {
        return role == "organizer" ||
               role == "participant";
    }
};

#endif
