
#include "database.hpp"

Database::Database(const std::string& connectionString)
    : connection(connectionString) {
}

bool Database::testConnection() {
    if (!connection.is_open()) {
        return false;
    }

    pqxx::work transaction(connection);
    pqxx::result result = transaction.exec("SELECT 1");
    transaction.commit();

    return !result.empty() && result[0][0].as<int>() == 1;
}

void Database::addStudent(const Student& student) {
    pqxx::work transaction(connection);

    transaction.exec_params(
        "INSERT INTO students (name, surname, department, email) "
        "VALUES ($1, $2, $3, $4)",
        student.name,
        student.surname,
        student.department,
        student.email
    );

    transaction.commit();
}

std::vector<Student> Database::getAllStudents() {
    pqxx::work transaction(connection);

    pqxx::result result = transaction.exec(
        "SELECT id, name, surname, department, email "
        "FROM students ORDER BY id"
    );

    std::vector<Student> students;

    for (const auto& row : result) {
        Student student;

        student.id = row["id"].as<int>();
        student.name = row["name"].as<std::string>();
        student.surname = row["surname"].as<std::string>();
        student.department = row["department"].as<std::string>();
        student.email = row["email"].as<std::string>();

        students.push_back(student);
    }

    transaction.commit();

    return students;
}

bool Database::updateStudent(int id, const Student& student) {
    pqxx::work transaction(connection);

    pqxx::result result = transaction.exec_params(
        "UPDATE students "
        "SET name = $1, surname = $2, department = $3, email = $4 "
        "WHERE id = $5",
        student.name,
        student.surname,
        student.department,
        student.email,
        id
    );

    transaction.commit();

    return result.affected_rows() > 0;
}

bool Database::deleteStudent(int id) {
    pqxx::work transaction(connection);

    pqxx::result result = transaction.exec_params(
        "DELETE FROM students WHERE id = $1",
        id
    );

    transaction.commit();

    return result.affected_rows() > 0;
}

