cmake_minimum_required(VERSION 3.16)

project(CampusEventManagement)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# MariaDB Connector/C
include_directories("C:/msys64/ucrt64/include/mariadb")
link_directories("C:/msys64/ucrt64/lib")

# Project header files
include_directories(include)

# Source files
file(GLOB SOURCES "src/*.cpp")

# Main application
add_executable(campus_event_management ${SOURCES})

# Link MariaDB library
target_link_libraries(campus_event_management mariadb)
