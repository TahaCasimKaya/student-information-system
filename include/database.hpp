
#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <pqxx/pqxx>
#include <string>

class Database {
private:
    pqxx::connection connection;

public:
    explicit Database(const std::string& connectionString);

    bool testConnection();
};

#endif
