#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>
#include <map>

#include "Operation.h"
#include "finance_repository.h"
#include "money_utils.h"
#include "validation.h"

namespace
{
    bool readPositiveAmount(long long& amount)
    {
        std::string input;
        while (true)
        {
            std::cout << "Введите сумму: ";
            if (!std::getline(std::cin, input))
            {
                return false;
            }

            if (convertToKopecks(input, amount) && amount > 0)
            {
                return true;
            }

            std::cout << "Некорректная сумма. Пример: 150 или 150.50\n";
        }
    }

    bool readPositiveInteger(const std::string& prompt, int& value)
    {
        std::string input;
        while (true)
        {
            std::cout << prompt;
            if (!std::getline(std::cin, input))
            {
                return false;
            }

            try
            {
                std::size_t processed = 0;
                const int parsed = std::stoi(input, &processed);
                if (processed == input.size() && parsed > 0)
                {
                    value = parsed;
                    return true;
                }
            }
            catch (...)
            {
            }

            std::cout << "Введите положительное целое число.\n";
        }
    }

    bool readDate(std::string& date)
    {
        while (true)
        {
            std::cout << "Введите дату (ДД.ММ.ГГГГ): ";
            if (!std::getline(std::cin, date))
            {
                return false;
            }

            if (validDate(date))
            {
                return true;
            }

            std::cout << "Некорректная дата.\n";
        }
    }

    bool readOperationType(bool& income)
    {
        std::string input;
        while (true)
        {
            std::cout << "Введите 1 для дохода или 0 для расхода: ";
            if (!std::getline(std::cin, input))
            {
                return false;
            }

            if (input == "1")
            {
                income = true;
                return true;
            }
            if (input == "0")
            {
                income = false;
                return true;
            }

            std::cout << "Введите только 1 или 0.\n";
        }
    }

    bool readTrueCostDetails(Operation& operation)
    {
        if (operation.income)
        {
            operation.purchaseReason = "Не указана";
            operation.necessary = true;
            return true;
        }

        std::cout << "\nПричина покупки:\n";
        std::cout << "1. Необходимость\n";
        std::cout << "2. Спонтанная покупка\n";
        std::cout << "3. Скидка или акция\n";
        std::cout << "4. Настроение\n";
        std::cout << "5. Влияние окружающих\n";
        std::cout << "6. Другое\n";

        std::string input;
        while (true)
        {
            std::cout << "Выберите причину: ";
            if (!std::getline(std::cin, input))
            {
                return false;
            }

            if (input == "1") operation.purchaseReason = "Необходимость";
            else if (input == "2") operation.purchaseReason = "Спонтанная покупка";
            else if (input == "3") operation.purchaseReason = "Скидка или акция";
            else if (input == "4") operation.purchaseReason = "Настроение";
            else if (input == "5") operation.purchaseReason = "Влияние окружающих";
            else if (input == "6") operation.purchaseReason = "Другое";
            else
            {
                std::cout << "Выберите число от 1 до 6.\n";
                continue;
            }
            break;
        }

        while (true)
        {
            std::cout << "Покупка была необходимой? (1 — да, 0 — нет): ";
            if (!std::getline(std::cin, input))
            {
                return false;
            }

            if (input == "1")
            {
                operation.necessary = true;
                return true;
            }
            if (input == "0")
            {
                operation.necessary = false;
                return true;
            }

            std::cout << "Введите только 1 или 0.\n";
        }
    }

    bool readMenuChoice(int& choice)
    {
        std::string input;
        while (true)
        {
            std::cout << "Ваш выбор: ";
            if (!std::getline(std::cin, input))
            {
                return false;
            }

            try
            {
                std::size_t processed = 0;
                choice = std::stoi(input, &processed);
                if (processed == input.size() && choice >= 1 && choice <= 12)
                {
                    return true;
                }
            }
            catch (...)
            {
            }

            std::cout << "В меню нет такого пункта.\n";
        }
    }

    bool readId(int& id, const std::string& prompt)
    {
        std::string input;
        while (true)
        {
            std::cout << prompt;
            if (!std::getline(std::cin, input))
            {
                return false;
            }

            try
            {
                std::size_t processed = 0;
                id = std::stoi(input, &processed);
                if (processed == input.size() && id > 0)
                {
                    return true;
                }
            }
            catch (...)
            {
            }

            std::cout << "Введите положительный целый ID.\n";
        }
    }

    void printOperation(const Operation& operation)
    {
        std::cout << "\nID: " << operation.id
                  << "\nСумма: " << convertToRubles(operation.amount) << " руб."
                  << "\nКатегория: " << operation.category
                  << "\nДата: " << operation.date
                  << "\nТип: " << (operation.income ? "Доход" : "Расход");

        if (!operation.income)
        {
            std::cout << "\nПричина покупки: " << operation.purchaseReason
                      << "\nНеобходимая покупка: " << (operation.necessary ? "Да" : "Нет");
        }

        std::cout << "\n";
    }

    bool refreshOperations(FinanceRepository& repository, std::vector<Operation>& operations)
    {
        std::string error;
        if (!repository.loadOperations(operations, error))
        {
            std::cout << "Ошибка загрузки операций: " << error << "\n";
            return false;
        }
        return true;
    }

    void addOperation(FinanceRepository& repository, std::vector<Operation>& operations)
    {
        Operation operation{};

        if (!readPositiveAmount(operation.amount))
        {
            return;
        }

        std::cout << "Введите категорию: ";
        if (!std::getline(std::cin, operation.category))
        {
            return;
        }

        if (operation.category.find_first_not_of(" \t\r\n") == std::string::npos)
        {
            std::cout << "Категория не может быть пустой.\n";
            return;
        }

        if (!readDate(operation.date) || !readOperationType(operation.income))
        {
            return;
        }

        if (!readTrueCostDetails(operation))
        {
            return;
        }

        std::string error;
        if (!repository.addOperation(operation, error))
        {
            std::cout << "Не удалось добавить операцию: " << error << "\n";
            return;
        }

        std::cout << "Операция добавлена. Присвоенный ID: " << operation.id << "\n";

        if (!operation.income)
        {
            double workHours = 0.0;
            if (repository.calculatePurchaseWorkHours(operation.amount, workHours, error))
            {
                std::cout << std::fixed << std::setprecision(2)
                          << "Эта покупка равна " << workHours << " рабочим часам.\n";
            }
            else
            {
                std::cout << error << "\n";
            }
        }

        refreshOperations(repository, operations);
    }

    void showOperations(const std::vector<Operation>& operations)
    {
        if (operations.empty())
        {
            std::cout << "Операций пока нет.\n";
            return;
        }

        for (const Operation& operation : operations)
        {
            printOperation(operation);
        }
    }

    void deleteOperation(FinanceRepository& repository, std::vector<Operation>& operations)
    {
        int id = 0;
        if (!readId(id, "Введите ID операции для удаления: "))
        {
            return;
        }

        std::string error;
        if (!repository.deleteOperation(id, error))
        {
            std::cout << "Не удалось удалить операцию: " << error << "\n";
            return;
        }

        std::cout << "Операция удалена.\n";
        refreshOperations(repository, operations);
    }

    void editOperation(FinanceRepository& repository, std::vector<Operation>& operations)
    {
        int id = 0;
        if (!readId(id, "Введите ID операции для изменения: "))
        {
            return;
        }

        Operation edited{};
        bool found = false;
        for (const Operation& operation : operations)
        {
            if (operation.id == id)
            {
                edited = operation;
                found = true;
                break;
            }
        }

        if (!found)
        {
            std::cout << "Операция не найдена.\n";
            return;
        }

        std::cout << "Текущие данные:";
        printOperation(edited);
        std::cout << "\nВведите новые данные операции.\n";

        if (!readPositiveAmount(edited.amount))
        {
            return;
        }

        std::cout << "Введите категорию: ";
        if (!std::getline(std::cin, edited.category) ||
            edited.category.find_first_not_of(" \t\r\n") == std::string::npos)
        {
            std::cout << "Категория не может быть пустой.\n";
            return;
        }

        if (!readDate(edited.date) || !readOperationType(edited.income))
        {
            return;
        }

        if (!readTrueCostDetails(edited))
        {
            return;
        }

        std::string error;
        if (!repository.updateOperation(edited, error))
        {
            std::cout << "Не удалось изменить операцию: " << error << "\n";
            return;
        }

        std::cout << "Операция изменена.\n";
        refreshOperations(repository, operations);
    }

    void filterByCategory(const std::vector<Operation>& operations)
    {
        std::string category;
        std::cout << "Введите категорию: ";
        std::getline(std::cin, category);

        bool found = false;
        for (const Operation& operation : operations)
        {
            if (operation.category == category)
            {
                printOperation(operation);
                found = true;
            }
        }

        if (!found)
        {
            std::cout << "Операции с такой категорией не найдены.\n";
        }
    }

    void filterByDate(const std::vector<Operation>& operations)
    {
        std::string date;
        if (!readDate(date))
        {
            return;
        }

        bool found = false;
        for (const Operation& operation : operations)
        {
            if (operation.date == date)
            {
                printOperation(operation);
                found = true;
            }
        }

        if (!found)
        {
            std::cout << "Операции за эту дату не найдены.\n";
        }
    }

    void configureTrueCost(FinanceRepository& repository)
    {
        long long monthlyIncome = 0;
        int monthlyWorkHours = 0;

        std::cout << "\nНастройка TrueCost\n";
        std::cout << "Укажите доход за месяц.\n";
        if (!readPositiveAmount(monthlyIncome))
        {
            return;
        }

        if (!readPositiveInteger("Сколько часов вы работаете в месяц: ", monthlyWorkHours))
        {
            return;
        }

        std::string error;
        if (!repository.saveTrueCostSettings(monthlyIncome, monthlyWorkHours, error))
        {
            std::cout << "Не удалось сохранить настройки TrueCost: " << error << "\n";
            return;
        }

        const double hourlyIncome = static_cast<double>(monthlyIncome) / monthlyWorkHours;
        std::cout << std::fixed << std::setprecision(2)
                  << "Настройки сохранены. Один рабочий час стоит "
                  << convertToRubles(static_cast<long long>(hourlyIncome)) << " руб.\n";
    }

    void showTrueCostReport(FinanceRepository& repository, const std::vector<Operation>& operations)
    {
        long long monthlyIncome = 0;
        int monthlyWorkHours = 0;
        bool configured = false;
        std::string error;

        if (!repository.loadTrueCostSettings(monthlyIncome, monthlyWorkHours, configured, error))
        {
            std::cout << "Не удалось загрузить настройки TrueCost: " << error << "\n";
            return;
        }

        if (!configured)
        {
            std::cout << "Сначала настройте TrueCost в пункте 11 меню.\n";
            return;
        }

        double totalWorkHours = 0.0;
        double necessaryWorkHours = 0.0;
        double optionalWorkHours = 0.0;
        std::map<std::string, double> reasonHours;
        int expenseCount = 0;

        std::cout << "\n===== TRUECOST: ЦЕНА ПОКУПОК ВО ВРЕМЕНИ =====\n";

        for (const Operation& operation : operations)
        {
            if (operation.income)
            {
                continue;
            }

            double workHours = 0.0;
            if (!repository.calculatePurchaseWorkHours(operation.amount, workHours, error))
            {
                std::cout << "Ошибка расчёта для операции " << operation.id << ": " << error << "\n";
                return;
            }

            ++expenseCount;
            totalWorkHours += workHours;
            reasonHours[operation.purchaseReason] += workHours;

            if (operation.necessary)
            {
                necessaryWorkHours += workHours;
            }
            else
            {
                optionalWorkHours += workHours;
            }

            std::cout << "\nОперация #" << operation.id
                      << " | " << operation.category
                      << " | " << convertToRubles(operation.amount) << " руб."
                      << "\nПричина: " << operation.purchaseReason
                      << "\nНеобходимая: " << (operation.necessary ? "Да" : "Нет")
                      << "\nЦена во времени: " << std::fixed << std::setprecision(2)
                      << workHours << " ч.\n";
        }

        if (expenseCount == 0)
        {
            std::cout << "Расходов пока нет.\n";
            return;
        }

        std::cout << "\nИТОГИ TRUECOST\n"
                  << "Всего расходов: " << expenseCount
                  << "\nРабочее время на все покупки: " << std::fixed << std::setprecision(2)
                  << totalWorkHours << " ч."
                  << "\nНа необходимые покупки: " << necessaryWorkHours << " ч."
                  << "\nНа необязательные покупки: " << optionalWorkHours << " ч.\n";

        std::cout << "\nРаспределение по причинам:\n";
        for (const auto& item : reasonHours)
        {
            std::cout << item.first << ": " << std::fixed << std::setprecision(2)
                      << item.second << " ч.\n";
        }
    }
}

int main()
{
    FinanceRepository repository;
    std::string error;

    if (!repository.open("database/finance_manager.db", error))
    {
        std::cout << "Не удалось открыть Finance Manager: " << error << "\n";
        return 1;
    }

    std::cout << "SQLite подключён. Используется основной счёт.\n";

    std::vector<Operation> operations;
    if (!refreshOperations(repository, operations))
    {
        return 1;
    }

    int choice = 0;
    while (choice != 12)
    {
        std::cout << "\n----------------------------\n";
        std::cout << "===== ФИНАНСОВЫЙ МЕНЕДЖЕР =====\n";
        std::cout << "1. Добавить операцию\n";
        std::cout << "2. Просмотреть операции\n";
        std::cout << "3. Посмотреть баланс\n";
        std::cout << "4. Посмотреть доходы\n";
        std::cout << "5. Посмотреть расходы\n";
        std::cout << "6. Удалить операцию\n";
        std::cout << "7. Изменить операцию\n";
        std::cout << "8. Фильтр по категории\n";
        std::cout << "9. Фильтр по дате\n";
        std::cout << "10. Настроить TrueCost\n";
        std::cout << "11. Отчёт TrueCost\n";
        std::cout << "12. Выход\n";

        if (!readMenuChoice(choice))
        {
            break;
        }

        switch (choice)
        {
            case 1:
                addOperation(repository, operations);
                break;

            case 2:
                showOperations(operations);
                break;

            case 3:
            case 4:
            case 5:
            {
                long long balance = 0;
                long long income = 0;
                long long expense = 0;
                int incomeCount = 0;
                int expenseCount = 0;

                if (!repository.getTotals(balance, income, expense, incomeCount, expenseCount, error))
                {
                    std::cout << "Ошибка расчёта: " << error << "\n";
                    break;
                }

                if (choice == 3)
                {
                    std::cout << "Баланс: " << convertToRubles(balance) << " руб.\n";
                }
                else if (choice == 4)
                {
                    std::cout << "Доходы: " << convertToRubles(income) << " руб.\n";
                    std::cout << "Количество доходных операций: " << incomeCount << "\n";
                }
                else
                {
                    std::cout << "Расходы: " << convertToRubles(expense) << " руб.\n";
                    std::cout << "Количество расходных операций: " << expenseCount << "\n";
                }
                break;
            }

            case 6:
                deleteOperation(repository, operations);
                break;

            case 7:
                editOperation(repository, operations);
                break;

            case 8:
                filterByCategory(operations);
                break;

            case 9:
                filterByDate(operations);
                break;

            case 10:
                configureTrueCost(repository);
                break;

            case 11:
                showTrueCostReport(repository, operations);
                break;

            case 12:
                std::cout << "Выход из программы.\n";
                break;
        }
    }

    return 0;
}
