#include "finance_repository.h"

#include <sqlite3.h>
#include <algorithm>
#include <cctype>

namespace
{
    class Statement
    {
    private:
        sqlite3_stmt* value = nullptr;

    public:
        ~Statement()
        {
            if (value != nullptr)
            {
                sqlite3_finalize(value);
            }
        }

        sqlite3_stmt** address()
        {
            return &value;
        }

        sqlite3_stmt* get() const
        {
            return value;
        }

        void reset()
        {
            if (value != nullptr)
            {
                sqlite3_finalize(value);
                value = nullptr;
            }
        }
    };

    void rollback(DatabaseManager& database, std::string& errorMessage)
    {
        const std::string originalError = errorMessage;
        std::string ignoredError;
        database.execute("ROLLBACK;", ignoredError);
        errorMessage = originalError;
    }

    std::string normalizeCategoryName(const std::string& name)
    {
        std::string result = name;
        for (char& symbol : result)
        {
            const unsigned char value = static_cast<unsigned char>(symbol);
            if (value < 128)
            {
                symbol = static_cast<char>(std::tolower(value));
            }
        }
        return result;
    }

    std::string dateToDatabase(const std::string& date)
    {
        // Преобразование ДД.ММ.ГГГГ в ГГГГ-ММ-ДД.
        return date.substr(6, 4) + "-" + date.substr(3, 2) + "-" + date.substr(0, 2);
    }

    std::string dateFromDatabase(const unsigned char* date)
    {
        if (date == nullptr)
        {
            return {};
        }

        const std::string value(reinterpret_cast<const char*>(date));
        if (value.size() != 10)
        {
            return value;
        }

        return value.substr(8, 2) + "." + value.substr(5, 2) + "." + value.substr(0, 4);
    }

    bool prepare(sqlite3* db, const char* sql, Statement& statement, std::string& errorMessage)
    {
        const int result = sqlite3_prepare_v2(db, sql, -1, statement.address(), nullptr);
        if (result != SQLITE_OK)
        {
            errorMessage = sqlite3_errmsg(db);
            return false;
        }
        return true;
    }

    bool hasOperationColumn(sqlite3* db, const char* columnName, bool& exists, std::string& errorMessage)
    {
        Statement statement;
        if (!prepare(db, "PRAGMA table_info(operations);", statement, errorMessage))
        {
            return false;
        }

        exists = false;
        int result = SQLITE_OK;
        while ((result = sqlite3_step(statement.get())) == SQLITE_ROW)
        {
            const auto* name = sqlite3_column_text(statement.get(), 1);
            if (name != nullptr && std::string(reinterpret_cast<const char*>(name)) == columnName)
            {
                exists = true;
                break;
            }
        }

        if (result != SQLITE_ROW && result != SQLITE_DONE)
        {
            errorMessage = sqlite3_errmsg(db);
            return false;
        }

        return true;
    }

}

bool FinanceRepository::open(const std::string& databasePath, std::string& errorMessage)
{
    if (!database.open(databasePath, errorMessage))
    {
        return false;
    }

    if (!ensureTrueCostSchema(errorMessage))
    {
        return false;
    }

    return ensurePrimaryAccount(errorMessage);
}

bool FinanceRepository::ensureTrueCostSchema(std::string& errorMessage)
{
    sqlite3* db = database.getConnection();
    bool hasPurchaseReason = false;
    bool hasNecessary = false;

    if (!hasOperationColumn(db, "purchase_reason", hasPurchaseReason, errorMessage))
    {
        return false;
    }

    if (!hasOperationColumn(db, "is_necessary", hasNecessary, errorMessage))
    {
        return false;
    }

    if (!hasPurchaseReason && !database.execute(
        "ALTER TABLE operations ADD COLUMN purchase_reason TEXT NOT NULL DEFAULT 'Не указана';",
        errorMessage))
    {
        return false;
    }

    if (!hasNecessary && !database.execute(
        "ALTER TABLE operations ADD COLUMN is_necessary INTEGER NOT NULL DEFAULT 1 CHECK(is_necessary IN (0, 1));",
        errorMessage))
    {
        return false;
    }

    if (!database.execute(
        "CREATE TABLE IF NOT EXISTS truecost_settings ("
        "id INTEGER PRIMARY KEY CHECK(id = 1), "
        "monthly_income INTEGER NOT NULL CHECK(typeof(monthly_income) = 'integer' AND monthly_income > 0), "
        "monthly_work_hours INTEGER NOT NULL CHECK(typeof(monthly_work_hours) = 'integer' AND monthly_work_hours > 0), "
        "updated_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);",
        errorMessage))
    {
        return false;
    }

    errorMessage.clear();
    return true;
}

bool FinanceRepository::ensurePrimaryAccount(std::string& errorMessage)
{
    sqlite3* db = database.getConnection();
    Statement findStatement;

    if (!prepare(db,
        "SELECT id FROM accounts WHERE account_type = 'regular' AND is_archived = 0 ORDER BY id LIMIT 1;",
        findStatement, errorMessage))
    {
        return false;
    }

    int result = sqlite3_step(findStatement.get());
    if (result == SQLITE_ROW)
    {
        primaryAccountId = sqlite3_column_int(findStatement.get(), 0);
        findStatement.reset();
        errorMessage.clear();
        return true;
    }

    findStatement.reset();
    if (result != SQLITE_DONE)
    {
        errorMessage = sqlite3_errmsg(db);
        return false;
    }

    Statement insertStatement;
    if (!prepare(db,
        "INSERT INTO accounts(name, account_type, balance) VALUES('Основной счёт', 'regular', 0);",
        insertStatement, errorMessage))
    {
        return false;
    }

    result = sqlite3_step(insertStatement.get());
    if (result != SQLITE_DONE)
    {
        errorMessage = sqlite3_errmsg(db);
        return false;
    }

    primaryAccountId = static_cast<int>(sqlite3_last_insert_rowid(db));
    errorMessage.clear();
    return true;
}

bool FinanceRepository::findOrCreateCategory(
    const std::string& name, bool income, int& categoryId, std::string& errorMessage)
{
    sqlite3* db = database.getConnection();
    const std::string normalizedName = normalizeCategoryName(name);
    const char* type = income ? "income" : "expense";

    Statement findStatement;
    if (!prepare(db,
        "SELECT id FROM categories WHERE name_normalized = ? AND type = ? AND is_archived = 0 LIMIT 1;",
        findStatement, errorMessage))
    {
        return false;
    }

    sqlite3_bind_text(findStatement.get(), 1, normalizedName.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(findStatement.get(), 2, type, -1, SQLITE_STATIC);

    int result = sqlite3_step(findStatement.get());
    if (result == SQLITE_ROW)
    {
        categoryId = sqlite3_column_int(findStatement.get(), 0);
        findStatement.reset();
        return true;
    }
    findStatement.reset();
    if (result != SQLITE_DONE)
    {
        errorMessage = sqlite3_errmsg(db);
        return false;
    }

    Statement insertStatement;
    if (!prepare(db,
        "INSERT INTO categories(name, name_normalized, type) VALUES(?, ?, ?);",
        insertStatement, errorMessage))
    {
        return false;
    }

    sqlite3_bind_text(insertStatement.get(), 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(insertStatement.get(), 2, normalizedName.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(insertStatement.get(), 3, type, -1, SQLITE_STATIC);

    result = sqlite3_step(insertStatement.get());
    if (result != SQLITE_DONE)
    {
        errorMessage = sqlite3_errmsg(db);
        return false;
    }

    categoryId = static_cast<int>(sqlite3_last_insert_rowid(db));
    return true;
}

bool FinanceRepository::updateAccountBalance(int accountId, long long delta, std::string& errorMessage)
{
    sqlite3* db = database.getConnection();
    Statement statement;

    if (!prepare(db, "UPDATE accounts SET balance = balance + ? WHERE id = ?;", statement, errorMessage))
    {
        return false;
    }

    sqlite3_bind_int64(statement.get(), 1, delta);
    sqlite3_bind_int(statement.get(), 2, accountId);

    if (sqlite3_step(statement.get()) != SQLITE_DONE || sqlite3_changes(db) != 1)
    {
        errorMessage = sqlite3_errmsg(db);
        return false;
    }

    return true;
}

bool FinanceRepository::loadOperations(std::vector<Operation>& operations, std::string& errorMessage)
{
    operations.clear();
    sqlite3* db = database.getConnection();
    Statement statement;

    const char* sql =
        "SELECT o.id, o.amount, c.name, o.operation_date, o.type, o.purchase_reason, o.is_necessary "
        "FROM operations AS o "
        "LEFT JOIN categories AS c ON c.id = o.category_id "
        "WHERE o.type IN ('income', 'expense') "
        "ORDER BY o.operation_date, o.id;";

    if (!prepare(db, sql, statement, errorMessage))
    {
        return false;
    }

    int result = SQLITE_OK;
    while ((result = sqlite3_step(statement.get())) == SQLITE_ROW)
    {
        Operation operation{};
        operation.id = sqlite3_column_int(statement.get(), 0);
        operation.amount = sqlite3_column_int64(statement.get(), 1);

        const auto* category = sqlite3_column_text(statement.get(), 2);
        operation.category = category != nullptr
            ? reinterpret_cast<const char*>(category)
            : "";

        operation.date = dateFromDatabase(sqlite3_column_text(statement.get(), 3));

        const auto* type = sqlite3_column_text(statement.get(), 4);
        operation.income = type != nullptr &&
            std::string(reinterpret_cast<const char*>(type)) == "income";

        const auto* purchaseReason = sqlite3_column_text(statement.get(), 5);
        operation.purchaseReason = purchaseReason != nullptr
            ? reinterpret_cast<const char*>(purchaseReason)
            : "Не указана";
        operation.necessary = sqlite3_column_int(statement.get(), 6) != 0;

        operations.push_back(operation);
    }

    if (result != SQLITE_DONE)
    {
        errorMessage = sqlite3_errmsg(db);
        return false;
    }

    errorMessage.clear();
    return true;
}

bool FinanceRepository::addOperation(Operation& operation, std::string& errorMessage)
{
    sqlite3* db = database.getConnection();
    if (!database.execute("BEGIN TRANSACTION;", errorMessage))
    {
        return false;
    }

    int categoryId = 0;
    if (!findOrCreateCategory(operation.category, operation.income, categoryId, errorMessage))
    {
        rollback(database, errorMessage);
        return false;
    }

    Statement statement;
    if (!prepare(db,
        "INSERT INTO operations(account_id, category_id, type, amount, operation_date, purchase_reason, is_necessary) "
        "VALUES(?, ?, ?, ?, ?, ?, ?);",
        statement, errorMessage))
    {
        rollback(database, errorMessage);
        return false;
    }

    const std::string type = operation.income ? "income" : "expense";
    const std::string isoDate = dateToDatabase(operation.date);

    sqlite3_bind_int(statement.get(), 1, primaryAccountId);
    sqlite3_bind_int(statement.get(), 2, categoryId);
    sqlite3_bind_text(statement.get(), 3, type.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(statement.get(), 4, operation.amount);
    sqlite3_bind_text(statement.get(), 5, isoDate.c_str(), -1, SQLITE_TRANSIENT);
    const std::string purchaseReason = operation.income ? "Не указана" : operation.purchaseReason;
    sqlite3_bind_text(statement.get(), 6, purchaseReason.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(statement.get(), 7, operation.income ? 1 : (operation.necessary ? 1 : 0));

    if (sqlite3_step(statement.get()) != SQLITE_DONE)
    {
        errorMessage = sqlite3_errmsg(db);
        rollback(database, errorMessage);
        return false;
    }

    operation.id = static_cast<int>(sqlite3_last_insert_rowid(db));

    const long long delta = operation.income ? operation.amount : -operation.amount;
    if (!updateAccountBalance(primaryAccountId, delta, errorMessage))
    {
        rollback(database, errorMessage);
        return false;
    }

    if (!database.execute("COMMIT;", errorMessage))
    {
        rollback(database, errorMessage);
        return false;
    }

    return true;
}

bool FinanceRepository::deleteOperation(int id, std::string& errorMessage)
{
    sqlite3* db = database.getConnection();
    if (!database.execute("BEGIN TRANSACTION;", errorMessage))
    {
        return false;
    }

    Statement findStatement;
    if (!prepare(db,
        "SELECT account_id, amount, type FROM operations WHERE id = ? AND type IN ('income', 'expense');",
        findStatement, errorMessage))
    {
        rollback(database, errorMessage);
        return false;
    }

    sqlite3_bind_int(findStatement.get(), 1, id);
    int result = sqlite3_step(findStatement.get());

    if (result != SQLITE_ROW)
    {
        errorMessage = result == SQLITE_DONE ? "Операция не найдена" : sqlite3_errmsg(db);
        rollback(database, errorMessage);
        return false;
    }

    const int accountId = sqlite3_column_int(findStatement.get(), 0);
    const long long amount = sqlite3_column_int64(findStatement.get(), 1);
    const auto* typeText = sqlite3_column_text(findStatement.get(), 2);
    const bool income = typeText != nullptr &&
        std::string(reinterpret_cast<const char*>(typeText)) == "income";
    findStatement.reset();

    Statement deleteStatement;
    if (!prepare(db, "DELETE FROM operations WHERE id = ?;", deleteStatement, errorMessage))
    {
        rollback(database, errorMessage);
        return false;
    }

    sqlite3_bind_int(deleteStatement.get(), 1, id);
    if (sqlite3_step(deleteStatement.get()) != SQLITE_DONE || sqlite3_changes(db) != 1)
    {
        errorMessage = sqlite3_errmsg(db);
        rollback(database, errorMessage);
        return false;
    }

    const long long delta = income ? -amount : amount;
    if (!updateAccountBalance(accountId, delta, errorMessage))
    {
        rollback(database, errorMessage);
        return false;
    }

    if (!database.execute("COMMIT;", errorMessage))
    {
        rollback(database, errorMessage);
        return false;
    }

    return true;
}

bool FinanceRepository::updateOperation(const Operation& operation, std::string& errorMessage)
{
    sqlite3* db = database.getConnection();
    if (!database.execute("BEGIN TRANSACTION;", errorMessage))
    {
        return false;
    }

    Statement oldStatement;
    if (!prepare(db,
        "SELECT account_id, amount, type FROM operations WHERE id = ? AND type IN ('income', 'expense');",
        oldStatement, errorMessage))
    {
        rollback(database, errorMessage);
        return false;
    }

    sqlite3_bind_int(oldStatement.get(), 1, operation.id);
    int result = sqlite3_step(oldStatement.get());

    if (result != SQLITE_ROW)
    {
        errorMessage = result == SQLITE_DONE ? "Операция не найдена" : sqlite3_errmsg(db);
        rollback(database, errorMessage);
        return false;
    }

    const int accountId = sqlite3_column_int(oldStatement.get(), 0);
    const long long oldAmount = sqlite3_column_int64(oldStatement.get(), 1);
    const auto* oldTypeText = sqlite3_column_text(oldStatement.get(), 2);
    const bool oldIncome = oldTypeText != nullptr &&
        std::string(reinterpret_cast<const char*>(oldTypeText)) == "income";
    oldStatement.reset();

    int categoryId = 0;
    if (!findOrCreateCategory(operation.category, operation.income, categoryId, errorMessage))
    {
        rollback(database, errorMessage);
        return false;
    }

    Statement updateStatement;
    if (!prepare(db,
        "UPDATE operations SET category_id = ?, type = ?, amount = ?, operation_date = ?, "
        "purchase_reason = ?, is_necessary = ?, updated_at = CURRENT_TIMESTAMP WHERE id = ?;",
        updateStatement, errorMessage))
    {
        rollback(database, errorMessage);
        return false;
    }

    const std::string type = operation.income ? "income" : "expense";
    const std::string isoDate = dateToDatabase(operation.date);

    sqlite3_bind_int(updateStatement.get(), 1, categoryId);
    sqlite3_bind_text(updateStatement.get(), 2, type.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(updateStatement.get(), 3, operation.amount);
    sqlite3_bind_text(updateStatement.get(), 4, isoDate.c_str(), -1, SQLITE_TRANSIENT);
    const std::string purchaseReason = operation.income ? "Не указана" : operation.purchaseReason;
    sqlite3_bind_text(updateStatement.get(), 5, purchaseReason.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(updateStatement.get(), 6, operation.income ? 1 : (operation.necessary ? 1 : 0));
    sqlite3_bind_int(updateStatement.get(), 7, operation.id);

    if (sqlite3_step(updateStatement.get()) != SQLITE_DONE)
    {
        errorMessage = sqlite3_errmsg(db);
        rollback(database, errorMessage);
        return false;
    }

    const long long oldDelta = oldIncome ? oldAmount : -oldAmount;
    const long long newDelta = operation.income ? operation.amount : -operation.amount;

    if (!updateAccountBalance(accountId, newDelta - oldDelta, errorMessage))
    {
        rollback(database, errorMessage);
        return false;
    }

    if (!database.execute("COMMIT;", errorMessage))
    {
        rollback(database, errorMessage);
        return false;
    }

    return true;
}

bool FinanceRepository::getTotals(long long& balance, long long& income, long long& expense,
    int& incomeCount, int& expenseCount, std::string& errorMessage)
{
    sqlite3* db = database.getConnection();
    Statement statement;

    if (!prepare(db,
        "SELECT "
        "COALESCE(SUM(CASE WHEN type = 'income' THEN amount ELSE 0 END), 0), "
        "COALESCE(SUM(CASE WHEN type = 'expense' THEN amount ELSE 0 END), 0), "
        "SUM(CASE WHEN type = 'income' THEN 1 ELSE 0 END), "
        "SUM(CASE WHEN type = 'expense' THEN 1 ELSE 0 END) "
        "FROM operations WHERE account_id = ? AND type IN ('income', 'expense');",
        statement, errorMessage))
    {
        return false;
    }

    sqlite3_bind_int(statement.get(), 1, primaryAccountId);
    const int result = sqlite3_step(statement.get());

    if (result != SQLITE_ROW)
    {
        errorMessage = sqlite3_errmsg(db);
        return false;
    }

    income = sqlite3_column_int64(statement.get(), 0);
    expense = sqlite3_column_int64(statement.get(), 1);
    incomeCount = sqlite3_column_int(statement.get(), 2);
    expenseCount = sqlite3_column_int(statement.get(), 3);
    balance = income - expense;

    errorMessage.clear();
    return true;
}


bool FinanceRepository::saveTrueCostSettings(
    long long monthlyIncome, int monthlyWorkHours, std::string& errorMessage)
{
    if (monthlyIncome <= 0 || monthlyWorkHours <= 0)
    {
        errorMessage = "Доход и количество рабочих часов должны быть больше нуля";
        return false;
    }

    sqlite3* db = database.getConnection();
    Statement statement;
    if (!prepare(db,
        "INSERT INTO truecost_settings(id, monthly_income, monthly_work_hours) VALUES(1, ?, ?) "
        "ON CONFLICT(id) DO UPDATE SET monthly_income = excluded.monthly_income, "
        "monthly_work_hours = excluded.monthly_work_hours, updated_at = CURRENT_TIMESTAMP;",
        statement, errorMessage))
    {
        return false;
    }

    sqlite3_bind_int64(statement.get(), 1, monthlyIncome);
    sqlite3_bind_int(statement.get(), 2, monthlyWorkHours);

    if (sqlite3_step(statement.get()) != SQLITE_DONE)
    {
        errorMessage = sqlite3_errmsg(db);
        return false;
    }

    errorMessage.clear();
    return true;
}

bool FinanceRepository::loadTrueCostSettings(
    long long& monthlyIncome, int& monthlyWorkHours, bool& configured, std::string& errorMessage)
{
    sqlite3* db = database.getConnection();
    Statement statement;
    if (!prepare(db,
        "SELECT monthly_income, monthly_work_hours FROM truecost_settings WHERE id = 1;",
        statement, errorMessage))
    {
        return false;
    }

    const int result = sqlite3_step(statement.get());
    if (result == SQLITE_ROW)
    {
        monthlyIncome = sqlite3_column_int64(statement.get(), 0);
        monthlyWorkHours = sqlite3_column_int(statement.get(), 1);
        configured = true;
        errorMessage.clear();
        return true;
    }

    if (result == SQLITE_DONE)
    {
        monthlyIncome = 0;
        monthlyWorkHours = 0;
        configured = false;
        errorMessage.clear();
        return true;
    }

    errorMessage = sqlite3_errmsg(db);
    return false;
}

bool FinanceRepository::calculatePurchaseWorkHours(
    long long purchaseAmount, double& workHours, std::string& errorMessage)
{
    if (purchaseAmount <= 0)
    {
        errorMessage = "Сумма покупки должна быть больше нуля";
        return false;
    }

    long long monthlyIncome = 0;
    int monthlyWorkHours = 0;
    bool configured = false;
    if (!loadTrueCostSettings(monthlyIncome, monthlyWorkHours, configured, errorMessage))
    {
        return false;
    }

    if (!configured)
    {
        errorMessage = "Сначала настройте месячный доход и рабочие часы в TrueCost";
        return false;
    }

    const double hourlyIncome = static_cast<double>(monthlyIncome) / monthlyWorkHours;
    workHours = static_cast<double>(purchaseAmount) / hourlyIncome;
    errorMessage.clear();
    return true;
}
