cmake_minimum_required(VERSION 3.16)

project(CampusEventManagement)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include project header files
include_directories(include)

# Source files
file(GLOB SOURCES "src/*.cpp")

# Main application
add_executable(campus_event_management ${SOURCES})
