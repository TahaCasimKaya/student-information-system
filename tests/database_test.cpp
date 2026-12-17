#include <gtest/gtest.h>
#include "database.hpp"

#include <cstdlib>
#include <string>

// Create a connection string using test database settings.
std::string getTestConnectionString() {
    const char* host = std::getenv("DB_HOST");
    const char* port = std::getenv("DB_PORT");
    const char* user = std::getenv("DB_USER");
    const char* password = std::getenv("DB_PASSWORD");

    if (!host || !port || !user || !password) {
        throw std::runtime_error(
            "Test database environment variables are missing."
        );
    }

    return "host=" + std::string(host) +
           " port=" + std::string(port) +
           " dbname=student_test_db" +
           " user=" + std::string(user) +
           " password='" + std::string(password) + "'";
}

// Test whether the application can connect to PostgreSQL.
TEST(DatabaseTest, ConnectionSuccessful) {
    Database database(getTestConnectionString());

    EXPECT_TRUE(database.testConnection());
}

// Test adding a student to the test database.
TEST(DatabaseTest, AddStudent) {
    Database database(getTestConnectionString());

    // Remove the previous test student if it exists.
    std::vector<Student> existingStudents = database.getAllStudents();

    for (const Student& existingStudent : existingStudents) {
        if (existingStudent.email == "integration.test@example.com") {
            database.deleteStudent(existingStudent.id);
        }
    }

    Student student;
    student.id = 0;
    student.name = "Test";
    student.surname = "Student";
    student.department = "Computer Engineering";
    student.email = "integration.test@example.com";

    database.addStudent(student);

    std::vector<Student> students = database.getAllStudents();
    // Remove a previous updated test student if it exists.
for (const Student& student : students) {
    if (student.email == "integration.updated@example.com") {
        database.deleteStudent(student.id);
    }
}

// Refresh the student list after cleanup.
students = database.getAllStudents();

    ASSERT_FALSE(students.empty());

    bool studentFound = false;

    for (const Student& addedStudent : students) {
        if (addedStudent.email == "integration.test@example.com") {
            studentFound = true;
            EXPECT_EQ(addedStudent.name, "Test");
            EXPECT_EQ(addedStudent.surname, "Student");
            break;
        }
    }

    EXPECT_TRUE(studentFound);
}

// Test retrieving students from the database.
TEST(DatabaseTest, GetAllStudents) {
    Database database(getTestConnectionString());

    std::vector<Student> students = database.getAllStudents();

    ASSERT_FALSE(students.empty());

    bool studentFound = false;

    for (const Student& student : students) {
        if (student.email == "integration.test@example.com") {
            studentFound = true;
            EXPECT_EQ(student.name, "Test");
            EXPECT_EQ(student.surname, "Student");
            break;
        }
    }

    EXPECT_TRUE(studentFound);
}

// Test updating an existing student.
TEST(DatabaseTest, UpdateStudent) {
    Database database(getTestConnectionString());

    std::vector<Student> students = database.getAllStudents();

    int studentId = -1;

    for (const Student& student : students) {
        if (student.email == "integration.test@example.com") {
            studentId = student.id;
            break;
        }
    }

    ASSERT_NE(studentId, -1);

    Student updatedStudent;
    updatedStudent.id = studentId;
    updatedStudent.name = "Updated";
    updatedStudent.surname = "Student";
    updatedStudent.department = "Software Engineering";
    updatedStudent.email = "integration.updated@example.com";

    EXPECT_TRUE(database.updateStudent(studentId, updatedStudent));

    std::vector<Student> updatedStudents = database.getAllStudents();

    bool studentFound = false;

    for (const Student& student : updatedStudents) {
        if (student.email == "integration.updated@example.com") {
            studentFound = true;
            EXPECT_EQ(student.name, "Updated");
            EXPECT_EQ(student.surname, "Student");
            EXPECT_EQ(student.department, "Software Engineering");
            break;
        }
    }

    EXPECT_TRUE(studentFound);
}

// Test deleting an existing student.
TEST(DatabaseTest, DeleteStudent) {
    Database database(getTestConnectionString());

    std::vector<Student> students = database.getAllStudents();

    int studentId = -1;

    for (const Student& student : students) {
        if (student.email == "integration.updated@example.com") {
            studentId = student.id;
            break;
        }
    }

    ASSERT_NE(studentId, -1);

    EXPECT_TRUE(database.deleteStudent(studentId));

    std::vector<Student> remainingStudents = database.getAllStudents();

    bool studentFound = false;

    for (const Student& student : remainingStudents) {
        if (student.id == studentId) {
            studentFound = true;
            break;
        }
    }

    EXPECT_FALSE(studentFound);
}
