#include "calculations.h"

long long raschetBalansa(const std::vector<Operation>& operations)
{
    long long balance = 0;

    for (std::size_t i{}; i < operations.size(); i++)
    {
        if (operations[i].income)
        {
            balance += operations[i].amount;
        }
        else
        {
            balance -= operations[i].amount;
        }
    }

    return balance;
}

long long raschetDohoda(const std::vector<Operation>& operations)
{
    long long totalIncome = 0;

    for (std::size_t i{}; i < operations.size(); i++)
    {
        if (operations[i].income)
        {
            totalIncome += operations[i].amount;
        }
    }

    return totalIncome;
}

int poluchitKolichestvoDohodnyhOperaciy(const std::vector<Operation>& operations)
{
    int incomeCount = 0;

    for (std::size_t i{}; i < operations.size(); i++)
    {
        if (operations[i].income)
        {
            incomeCount++;
        }
    }

    return incomeCount;
}

long long raschetRashod(const std::vector<Operation>& operations)
{
    long long totalExpense = 0;

    for (std::size_t i{}; i < operations.size(); i++)
    {
        if (!operations[i].income)
        {
            totalExpense += operations[i].amount;
        }
    }

    return totalExpense;
}

int poluchitKolichestvoRashodnyhOperaciy(const std::vector<Operation>& operations)
{
    int expenseCount = 0;

    for (std::size_t i{}; i < operations.size(); i++)
    {
        if (!operations[i].income)
        {
            expenseCount++;
        }
    }

    return expenseCount;
}