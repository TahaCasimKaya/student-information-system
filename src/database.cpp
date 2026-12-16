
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
