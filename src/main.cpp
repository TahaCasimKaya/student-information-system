
#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include <string>

#include "database.hpp"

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

        std::cout << "====================================\n";
        std::cout << "   STUDENT INFORMATION SYSTEM\n";
        std::cout << "====================================\n";

        Database database(connectionString);

        if (database.testConnection()) {
            std::cout << "Database connection successful!\n";
            std::cout << "PostgreSQL query executed successfully!\n";
        } else {
            std::cout << "Database connection test failed.\n";
            return 1;
        }

    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}

