
#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <pqxx/pqxx>
#include <string>
#include <vector>
#include "student.hpp"

class Database {
private:
    pqxx::connection connection;

public:
    explicit Database(const std::string& connectionString);

    bool testConnection();

    void addStudent(const Student& student);
    std::vector<Student> getAllStudents();
    bool updateStudent(int id, const Student& student);
    bool deleteStudent(int id);
};

#endif

