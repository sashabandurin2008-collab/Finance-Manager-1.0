#include "calculations.h"

double raschetBalansa(const std::vector<Operation>& operations) {
    double balance = 0;

    for (std::size_t i{}; i < operations.size(); i++) {
        if (operations[i].income) {
            balance += operations[i].amount;
        }
        else {
            balance -= operations[i].amount;
        }
    }

    return balance;
}

double raschetDohoda(const std::vector<Operation>& operations) {
    double totalIncome = 0;

    for (std::size_t i{}; i < operations.size(); i++) {
        if (operations[i].income) {
            totalIncome += operations[i].amount;
        }
    }

    return totalIncome;
}

int poluchitKolichestvoDohodnyhOperaciy(const std::vector<Operation>& operations) {
    int incomeCount = 0;

    for (std::size_t i{}; i < operations.size(); i++) {
        if (operations[i].income) {
            incomeCount++;
        }
    }

    return incomeCount;
}

double raschetRashod(const std::vector<Operation>& operations) {
    double totalExpense = 0;

    for (std::size_t i{}; i < operations.size(); i++) {
        if (!operations[i].income) {
            totalExpense += operations[i].amount;
        }
    }

    return totalExpense;
}

int poluchitKolichestvoRashodnyhOperaciy(const std::vector<Operation>& operations) {
    int expenseCount = 0;

    for (std::size_t i{}; i < operations.size(); i++) {
        if (!operations[i].income) {
            expenseCount++;
        }
    }

    return expenseCount;
}