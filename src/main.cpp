
#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <limits>

#include "database.hpp"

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

        int choice;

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

            if (choice == 1) {
                Student student;

                std::cout << "Enter name: ";
                std::getline(std::cin, student.name);

                std::cout << "Enter surname: ";
                std::getline(std::cin, student.surname);

                std::cout << "Enter department: ";
                std::getline(std::cin, student.department);

                std::cout << "Enter email: ";
                std::getline(std::cin, student.email);

                database.addStudent(student);
                std::cout << "Student added successfully!\n";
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
                        std::cout << "Surname: " << student.surname << '\n';
                        std::cout << "Department: "
                                  << student.department << '\n';
                        std::cout << "Email: " << student.email << '\n';
                        std::cout << "-------------------------\n";
                    }
                }
            }
            else if (choice == 3) {
                int id;
                Student student;

                std::cout << "Enter student ID to update: ";
                if (!(std::cin >> id)) {
                    std::cout << "Invalid ID.\n";
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(), '\n'
                    );
                    continue;
                }
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n'
                );

                std::cout << "Enter new name: ";
                std::getline(std::cin, student.name);

                std::cout << "Enter new surname: ";
                std::getline(std::cin, student.surname);

                std::cout << "Enter new department: ";
                std::getline(std::cin, student.department);

                std::cout << "Enter new email: ";
                std::getline(std::cin, student.email);

                if (database.updateStudent(id, student)) {
                    std::cout << "Student updated successfully!\n";
                } else {
                    std::cout << "Student not found.\n";
                }
            }
            else if (choice == 4) {
                int id;

                std::cout << "Enter student ID to delete: ";

                if (!(std::cin >> id)) {
                    std::cout << "Invalid ID.\n";
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(), '\n'
                    );
                    continue;
                }

                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n'
                );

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

        } while (choice != 5);

    } catch (const std::exception& error) {
        std::cerr << "Application error: "
                  << error.what() << '\n';
        return 1;
    }

    return 0;
}

