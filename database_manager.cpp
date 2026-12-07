#include "database_manager.h"

DatabaseManager::~DatabaseManager()
{
    close();
}

bool DatabaseManager::open(const std::string& databasePath, std::string& errorMessage)
{
    if (database != nullptr)
    {
        close();
    }

    int result = sqlite3_open(databasePath.c_str(), &database);

    if (result != SQLITE_OK)
    {
        errorMessage = database != nullptr
            ? sqlite3_errmsg(database)
            : "Не удалось выделить объект соединения SQLite";

        close();
        return false;
    }

    if (!execute("PRAGMA foreign_keys = ON;", errorMessage))
    {
        close();
        return false;
    }

    sqlite3_stmt* statement = nullptr;
    result = sqlite3_prepare_v2(
        database,
        "PRAGMA foreign_keys;",
        -1,
        &statement,
        nullptr
    );

    if (result != SQLITE_OK)
    {
        errorMessage = sqlite3_errmsg(database);
        close();
        return false;
    }

    result = sqlite3_step(statement);
    bool foreignKeysEnabled =
        result == SQLITE_ROW && sqlite3_column_int(statement, 0) == 1;

    sqlite3_finalize(statement);

    if (!foreignKeysEnabled)
    {
        errorMessage = "Не удалось включить проверку внешних ключей SQLite";
        close();
        return false;
    }

    errorMessage.clear();
    return true;
}

void DatabaseManager::close()
{
    if (database != nullptr)
    {
        sqlite3_close(database);
        database = nullptr;
    }
}

bool DatabaseManager::isOpen() const
{
    return database != nullptr;
}

sqlite3* DatabaseManager::getConnection() const
{
    return database;
}

bool DatabaseManager::execute(const std::string& sql, std::string& errorMessage)
{
    if (database == nullptr)
    {
        errorMessage = "База данных не открыта";
        return false;
    }

    char* error = nullptr;
    int result = sqlite3_exec(database, sql.c_str(), nullptr, nullptr, &error);

    if (result != SQLITE_OK)
    {
        errorMessage = error != nullptr ? error : sqlite3_errmsg(database);
        sqlite3_free(error);
        return false;
    }

    errorMessage.clear();
    return true;
}
