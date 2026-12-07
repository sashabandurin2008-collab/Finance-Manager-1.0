#pragma once

#include "Operation.h"
#include "database_manager.h"

#include <string>
#include <vector>

class FinanceRepository
{
private:
    DatabaseManager database;
    int primaryAccountId = 0;

    bool ensureTrueCostSchema(std::string& errorMessage);
    bool findOrCreateCategory(const std::string& name, bool income, int& categoryId, std::string& errorMessage);
    bool updateAccountBalance(int accountId, long long delta, std::string& errorMessage);

public:
    bool open(const std::string& databasePath, std::string& errorMessage);
    bool ensurePrimaryAccount(std::string& errorMessage);
    bool loadOperations(std::vector<Operation>& operations, std::string& errorMessage);
    bool addOperation(Operation& operation, std::string& errorMessage);
    bool deleteOperation(int id, std::string& errorMessage);
    bool updateOperation(const Operation& operation, std::string& errorMessage);
    bool getTotals(long long& balance, long long& income, long long& expense,
                   int& incomeCount, int& expenseCount, std::string& errorMessage);

    bool saveTrueCostSettings(long long monthlyIncome, int monthlyWorkHours, std::string& errorMessage);
    bool loadTrueCostSettings(long long& monthlyIncome, int& monthlyWorkHours,
                              bool& configured, std::string& errorMessage);
    bool calculatePurchaseWorkHours(long long purchaseAmount, double& workHours, std::string& errorMessage);
};
