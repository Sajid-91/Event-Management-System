#include "PasswordHasher.h"

#include <sodium.h>
#include <stdexcept>

using namespace std;

string PasswordHasher::hashPassword(const string& password) {

    if (sodium_init() < 0) {
        throw runtime_error("libsodium initialization failed!");
    }

    char hashedPassword[crypto_pwhash_STRBYTES];

    if (crypto_pwhash_str(
            hashedPassword,
            password.c_str(),
            password.length(),
            crypto_pwhash_OPSLIMIT_INTERACTIVE,
            crypto_pwhash_MEMLIMIT_INTERACTIVE
        ) != 0) {

        throw runtime_error("Password hashing failed!");
    }

    return string(hashedPassword);
}

bool PasswordHasher::verifyPassword(
    const string& password,
    const string& storedHash
) {

    if (sodium_init() < 0) {
        throw runtime_error("libsodium initialization failed!");
    }

    return crypto_pwhash_str_verify(
        storedHash.c_str(),
        password.c_str(),
        password.length()
    ) == 0;
}
