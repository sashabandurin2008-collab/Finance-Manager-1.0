#pragma once

#include <sqlite3.h>
#include <string>

class DatabaseManager
{
private:
    sqlite3* database = nullptr;

public:
    DatabaseManager() = default;
    ~DatabaseManager();

    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    bool open(const std::string& databasePath, std::string& errorMessage);
    void close();

    bool isOpen() const;
    sqlite3* getConnection() const;
    bool execute(const std::string& sql, std::string& errorMessage);
};
