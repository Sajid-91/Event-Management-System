cmake_minimum_required(VERSION 3.16)

project(CampusEventManagement)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(PkgConfig REQUIRED)
pkg_check_modules(SODIUM REQUIRED IMPORTED_TARGET libsodium)

# MariaDB configuration
if(WIN32)
    include_directories("C:/msys64/ucrt64/include/mariadb")
    link_directories("C:/msys64/ucrt64/lib")
    set(MARIADB_TARGET mariadb)
else()
    pkg_check_modules(MARIADB REQUIRED IMPORTED_TARGET libmariadb)
    set(MARIADB_TARGET PkgConfig::MARIADB)
endif()

# Project header files
include_directories(include)

# Source files
file(GLOB SOURCES "src/*.cpp")

# Main application
add_executable(campus_event_management ${SOURCES})

target_link_libraries(campus_event_management
    ${MARIADB_TARGET}
    PkgConfig::SODIUM
)

# Password hashing test
add_executable(password_hasher_test
    tests/password_hasher_test.cpp
    src/PasswordHasher.cpp
)
target_include_directories(password_hasher_test PRIVATE include)
target_link_libraries(password_hasher_test PkgConfig::SODIUM)

# User registration test
add_executable(user_registration_test
    tests/user_registration_test.cpp
    src/UserManager.cpp
    src/PasswordHasher.cpp
    src/Database.cpp
)
target_include_directories(user_registration_test PRIVATE include)
target_link_libraries(user_registration_test
    ${MARIADB_TARGET}
    PkgConfig::SODIUM
)

# User login test
add_executable(user_login_test
    tests/user_login_test.cpp
    src/UserManager.cpp
    src/PasswordHasher.cpp
    src/Database.cpp
)
target_include_directories(user_login_test PRIVATE include)
target_link_libraries(user_login_test
    ${MARIADB_TARGET}
    PkgConfig::SODIUM
)

# Authentication test
add_executable(auth_manager_test
    tests/auth_manager_test.cpp
    src/AuthManager.cpp
)
target_include_directories(auth_manager_test PRIVATE include)
target_link_libraries(auth_manager_test PkgConfig::SODIUM)

# User profile test
add_executable(user_profile_test
    tests/user_profile_test.cpp
    src/UserManager.cpp
    src/PasswordHasher.cpp
    src/Database.cpp
)
target_include_directories(user_profile_test PRIVATE include)
target_link_libraries(user_profile_test
    ${MARIADB_TARGET}
    PkgConfig::SODIUM
)

# Profile service test
add_executable(profile_service_test
    tests/profile_service_test.cpp
    src/ProfileService.cpp
    src/AuthManager.cpp
    src/UserManager.cpp
    src/PasswordHasher.cpp
    src/Database.cpp
)
target_include_directories(profile_service_test PRIVATE include)
target_link_libraries(profile_service_test
    ${MARIADB_TARGET}
    PkgConfig::SODIUM
)

# Input validation test
add_executable(input_validation_test
    tests/input_validation_test.cpp
)
target_include_directories(input_validation_test PRIVATE include)

# User management integration test
add_executable(user_management_integration_test
    tests/user_management_integration_test.cpp
    src/UserManager.cpp
    src/PasswordHasher.cpp
    src/Database.cpp
    src/AuthManager.cpp
    src/ProfileService.cpp
)
target_include_directories(user_management_integration_test PRIVATE include)
target_link_libraries(user_management_integration_test
    ${MARIADB_TARGET}
    PkgConfig::SODIUM
)

# Event creation test
add_executable(event_creation_test
    tests/event_creation_test.cpp
    src/EventManager.cpp
    src/UserManager.cpp
    src/PasswordHasher.cpp
    src/Database.cpp
)
target_include_directories(event_creation_test PRIVATE include)
target_link_libraries(event_creation_test
    ${MARIADB_TARGET}
    PkgConfig::SODIUM
)

# Event viewing test
add_executable(event_viewing_test
    tests/event_viewing_test.cpp
    src/EventManager.cpp
    src/Database.cpp
)
target_include_directories(event_viewing_test PRIVATE include)
target_link_libraries(event_viewing_test ${MARIADB_TARGET})

# Event updating test
add_executable(event_updating_test
    tests/event_updating_test.cpp
    src/EventManager.cpp
    src/Database.cpp
)
target_include_directories(event_updating_test PRIVATE include)
target_link_libraries(event_updating_test ${MARIADB_TARGET})

# Event deletion test
add_executable(event_deletion_test
    tests/event_deletion_test.cpp
    src/EventManager.cpp
    src/Database.cpp
)
target_include_directories(event_deletion_test PRIVATE include)
target_link_libraries(event_deletion_test ${MARIADB_TARGET})

# Event registration test
add_executable(event_registration_test
    tests/event_registration_test.cpp
    src/RegistrationManager.cpp
    src/Database.cpp
)
target_include_directories(event_registration_test PRIVATE include)
target_link_libraries(event_registration_test ${MARIADB_TARGET})
# Mock-based QueryExecutor test
add_executable(query_executor_mock_test
    tests/query_executor_mock_test.cpp
    src/QueryExecutor.cpp
)

target_include_directories(query_executor_mock_test PRIVATE include tests)
