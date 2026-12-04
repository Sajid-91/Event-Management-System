#ifndef PASSWORD_HASHING_STRATEGY_H
#define PASSWORD_HASHING_STRATEGY_H

#include <string>
#include <sodium.h>
#include <stdexcept>

class PasswordHashingStrategy {
public:
    virtual ~PasswordHashingStrategy() = default;

    virtual std::string hashPassword(
        const std::string& password
    ) = 0;

    virtual bool verifyPassword(
        const std::string& password,
        const std::string& storedHash
    ) = 0;
};

class SodiumPasswordHashingStrategy
    : public PasswordHashingStrategy {

public:
    std::string hashPassword(
        const std::string& password
    ) override {

        if (sodium_init() < 0) {
            throw std::runtime_error(
                "libsodium initialization failed!"
            );
        }

        char hashedPassword[crypto_pwhash_STRBYTES];

        if (crypto_pwhash_str(
                hashedPassword,
                password.c_str(),
                password.length(),
                crypto_pwhash_OPSLIMIT_INTERACTIVE,
                crypto_pwhash_MEMLIMIT_INTERACTIVE
            ) != 0) {

            throw std::runtime_error(
                "Password hashing failed!"
            );
        }

        return std::string(hashedPassword);
    }

    bool verifyPassword(
        const std::string& password,
        const std::string& storedHash
    ) override {

        if (sodium_init() < 0) {
            throw std::runtime_error(
                "libsodium initialization failed!"
            );
        }

        return crypto_pwhash_str_verify(
            storedHash.c_str(),
            password.c_str(),
            password.length()
        ) == 0;
    }
};

#endif
