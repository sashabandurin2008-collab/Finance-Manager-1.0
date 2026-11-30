#include <iostream>
#include <string>
#include <vector>
#include <cstddef>

#include "Operation.h"
#include "calculations.h"
#include "operations.h"
#include "file_manager.h"

int main()
{
    std::vector<Operation> operations;
    int choice = 0;

    bool canSave = loadOperations(operations);

    while(choice != 10)
    {
        std::cout << "\n----------------------------\n";
        std::cout << "===== FINANCE MANAGER =====\n";
        std::cout << "1. Добавить операцию\n";
        std::cout << "2. Показать операции\n";
        std::cout << "3. Посчитать баланс\n";
        std::cout << "4. Посчитать доходы\n";
        std::cout << "5. Посчитать расходы\n";
        std::cout << "6. Удалить операцию\n";
        std::cout << "7. Редактировать операцию\n";
        std::cout << "8. Фильтр по категории\n";
        std::cout << "9. Фильтр по дате\n";
        std::cout << "10. Выход\n";

        std::string input;
        std::size_t pos;

        while(true)
        {
            try
            {
                std::getline(std::cin, input);
                choice = std::stoi(input, &pos);
            }
            catch(...)
            {
                std::cout << "В меню нет такого пункта ";
                continue;
            }

            if(pos != input.size())
            {
                std::cout << "В меню нет такого пункта ";
                continue;
            }

            if(choice < 1 || choice > 10)
            {
                std::cout << "В меню нет такого пункта ";
                continue;
            }

            break;
        }

        std::cout << "Ваш выбор: " << choice << "\n";

        switch(choice)
        {
            case 1:
            {
                Operation operation;
                vvodOperation(operation, operations);
                operations.push_back(operation);
                break;
            }

            case 2:
                if(operations.empty())
                {
                    std::cout << "Операций пока нет\n";
                }
                else
                {
                    for(std::size_t i{};; i < operations.size(); i++)
                    {
                        pokazOperation(operations[i]);
                    }
                }
                break;

            case 3:
                std::cout << "Баланс: " << raschetBalansa(operations) << "\n";
                break;

            case 4:
                std::cout << "Доходы: " << raschetDohoda(operations) << "\n";
                std::cout << "Количество доходных операций: "
                          << poluchitKolichestvoDohodnyhOperaciy(operations) << "\n";
                break;

            case 5:
                std::cout << "Расходы: " << raschetRashod(operations) << "\n";
                std::cout << "Количество расходных операций: "
                          << poluchitKolichestvoRashodnyhOperaciy(operations) << "\n";
                break;

            case 6:
            {
                int id;

                while(true)
                {
                    try
                    {
                        std::cout << "Введите ID операции для удаления: ";
                        std::getline(std::cin, input);
                        id = std::stoi(input, &pos);
                    }
                    catch(...)
                    {
                        std::cout << "Неверно введен ID";
                        continue;
                    }

                    if(pos != input.size())
                    {
                        std::cout << "Неверно введен ID";
                        continue;
                    }

                    if(id <= 0)
                    {
                        std::cout << "Неверно введен ID";
                        continue;
                    }

                    break;
                }

                deleteOperation(operations, id);
                break;
            }

            case 7:
            {
                int id;

                while(true)
                {
                    try
                    {
                        std::cout << "Введите ID операции: ";
                        std::getline(std::cin, input);
                        id = std::stoi(input, &pos);
                    }
                    catch(...)
                    {
                        std::cout << "Ошибка! Введите целое число: ";
                        continue;
                    }

                    if(pos != input.size())
                    {
                        std::cout << "Ошибка! Введите только целое число: ";
                        continue;
                    }

                    if(id <= 0)
                    {
                        std::cout << "ID должен быть больше нуля: ";
                        continue;
                    }

                    break;
                }

                editOperation(operations, id);
                break;
            }

            case 8:
                filterByCategory(operations);
                break;

            case 9:
                filterByDate(operations);
                break;

            case 10:
                std::cout << "\nВыход из программы\n";
                break;

            default:
                std::cout << "Неверный ввод\n";
                break;
        }
    }

    saveOperations(operations, canSave);

    return 0;
}
