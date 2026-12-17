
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


# Enable testing
enable_testing()

# Find Google Test
find_package(GTest REQUIRED)

# Create validation test executable
add_executable(validation_tests
    tests/validation_test.cpp
)

# Include project headers
target_include_directories(validation_tests PRIVATE include)

# Link Google Test
target_link_libraries(validation_tests PRIVATE GTest::gtest_main)

# Register tests
include(GoogleTest)
gtest_discover_tests(validation_tests)

# Create database integration test executable
add_executable(database_tests
    tests/database_test.cpp
    src/database.cpp
)

# Include project headers
target_include_directories(database_tests PRIVATE include)

# Link PostgreSQL and Google Test
target_link_libraries(database_tests
    PRIVATE
    PkgConfig::PQXX
    GTest::gtest_main
)

# Register database integration tests
add_test(NAME database_tests COMMAND database_tests)
