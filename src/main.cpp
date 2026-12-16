
#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <limits>
#include <vector>
#include <cctype>

#include "database.hpp"

// Check whether a string contains only whitespace.
bool isEmpty(const std::string& value) {
    for (char character : value) {
        if (!std::isspace(static_cast<unsigned char>(character))) {
            return false;
        }
    }
    return true;
}

// Simple email format validation.
bool isValidEmail(const std::string& email) {
    size_t atPosition = email.find('@');
    size_t dotPosition = email.rfind('.');

    if (atPosition == std::string::npos ||
        dotPosition == std::string::npos) {
        return false;
    }

    if (atPosition == 0 || dotPosition <= atPosition + 1) {
        return false;
    }

    if (dotPosition == email.length() - 1) {
        return false;
    }

    if (email.find(' ') != std::string::npos) {
        return false;
    }

    return true;
}

// Get and validate student information.
bool getStudentInformation(Student& student) {
    std::cout << "Enter name: ";
    std::getline(std::cin, student.name);

    std::cout << "Enter surname: ";
    std::getline(std::cin, student.surname);

    std::cout << "Enter department: ";
    std::getline(std::cin, student.department);

    std::cout << "Enter email: ";
    std::getline(std::cin, student.email);

    if (isEmpty(student.name) ||
        isEmpty(student.surname) ||
        isEmpty(student.department) ||
        isEmpty(student.email)) {
        std::cout << "Error: No field can be empty.\n";
        return false;
    }

    if (!isValidEmail(student.email)) {
        std::cout << "Error: Invalid email format.\n";
        return false;
    }

    return true;
}

// Get a positive student ID.
bool getStudentId(int& id) {
    std::cout << "Enter student ID: ";

    if (!(std::cin >> id)) {
        std::cout << "Error: Please enter a valid number.\n";
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
        return false;
    }

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(), '\n'
    );

    if (id <= 0) {
        std::cout << "Error: Student ID must be positive.\n";
        return false;
    }

    return true;
}

void displayMenu() {
    std::cout << "\n====================================\n";
    std::cout << "   STUDENT INFORMATION SYSTEM\n";
    std::cout << "====================================\n";
    std::cout << "1. Add Student\n";
    std::cout << "2. List All Students\n";
    std::cout << "3. Update Student\n";
    std::cout << "4. Delete Student\n";
    std::cout << "5. Exit\n";
    std::cout << "Choose an option: ";
}

int main() {
    try {
        const char* host = std::getenv("DB_HOST");
        const char* port = std::getenv("DB_PORT");
        const char* name = std::getenv("DB_NAME");
        const char* user = std::getenv("DB_USER");
        const char* password = std::getenv("DB_PASSWORD");

        if (!host || !port || !name || !user || !password) {
            throw std::runtime_error(
                "Database environment variables are missing."
            );
        }

        std::string connectionString =
            "host=" + std::string(host) +
            " port=" + std::string(port) +
            " dbname=" + std::string(name) +
            " user=" + std::string(user) +
            " password='" + std::string(password) + "'";

        Database database(connectionString);

        std::cout << "Database connection successful!\n";

        int choice = 0;

        do {
            displayMenu();

            if (!(std::cin >> choice)) {
                std::cout << "Invalid input. Please enter a number.\n";
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n'
                );
                continue;
            }

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            try {
                if (choice == 1) {
                    Student student;

                    if (getStudentInformation(student)) {
                        database.addStudent(student);
                        std::cout << "Student added successfully!\n";
                    }
                }
                else if (choice == 2) {
                    std::vector<Student> students =
                        database.getAllStudents();

                    if (students.empty()) {
                        std::cout << "No students found.\n";
                    } else {
                        std::cout << "\n--- Student List ---\n";

                        for (const Student& student : students) {
                            std::cout << "ID: " << student.id << '\n';
                            std::cout << "Name: " << student.name << '\n';
                            std::cout << "Surname: "
                                      << student.surname << '\n';
                            std::cout << "Department: "
                                      << student.department << '\n';
                            std::cout << "Email: "
                                      << student.email << '\n';
                            std::cout << "-------------------------\n";
                        }
                    }
                }
                else if (choice == 3) {
                    int id;
                    Student student;

                    if (!getStudentId(id)) {
                        continue;
                    }

                    std::cout << "Enter new information:\n";

                    if (getStudentInformation(student)) {
                        if (database.updateStudent(id, student)) {
                            std::cout << "Student updated successfully!\n";
                        } else {
                            std::cout << "Student not found.\n";
                        }
                    }
                }
                else if (choice == 4) {
                    int id;

                    if (!getStudentId(id)) {
                        continue;
                    }

                    if (database.deleteStudent(id)) {
                        std::cout << "Student deleted successfully!\n";
                    } else {
                        std::cout << "Student not found.\n";
                    }
                }
                else if (choice == 5) {
                    std::cout << "Exiting application. Goodbye!\n";
                }
                else {
                    std::cout << "Invalid option. Please try again.\n";
                }
            }
            catch (const std::exception& error) {
                std::cerr << "Operation failed: "
                          << error.what() << '\n';
                std::cerr << "You can continue using the application.\n";
            }

        } while (choice != 5);

    }
    catch (const std::exception& error) {
        std::cerr << "Application error: "
                  << error.what() << '\n';
        return 1;
    }

    return 0;
}

