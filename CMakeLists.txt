
cmake_minimum_required(VERSION 3.16)

project(StudentInformationSystem
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

add_executable(sis-app
    src/main.cpp
    src/database.cpp
)

target_include_directories(sis-app PRIVATE include)

target_link_libraries(sis-app PRIVATE PkgConfig::PQXX)

