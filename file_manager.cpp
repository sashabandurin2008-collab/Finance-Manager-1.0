
#include "file_manager.h"
#include "validation.h"
#include "operations.h"
#include "money_utils.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <filesystem>
#include <cstddef>

bool loadOperations(std::vector<Operation>& operations)
{
    std::error_code fileError;

    bool fileExists = std::filesystem::exists("Data.txt", fileError);
    bool canSave = true;

    if(fileError)
    {
        std::cout << "Ошибка: не удалось проверить существование файла\n";
        return false;
    }

    if(!fileExists)
    {
        std::cout << "Файл пока не найден, начинаем с пустого списка\n";
        return true;
    }

    std::ifstream inputFile("Data.txt");

    if(!inputFile.is_open())
    {
        std::cout << "Ошибка: файл существует, но его не удалось открыть\n";
        return false;
    }

    std::string line;

    while(std::getline(inputFile, line))
    {
        std::stringstream stream(line);

        std::string idText;
        std::string amountText;
        std::string category;
        std::string date;
        std::string incomeText;

        if(!std::getline(stream, idText, ';') ||
           !std::getline(stream, amountText, ';') ||
           !std::getline(stream, category, ';') ||
           !std::getline(stream, date, ';') ||
           !std::getline(stream, incomeText, ';'))
        {
            std::cout << "Ошибка: неполная запись в файле\n";
            canSave = false;
            continue;
        }

        std::string extraField;

        if(std::getline(stream, extraField, ';'))
        {
            std::cout << "Ошибка: лишние данные в записи\n";
            canSave = false;
            continue;
        }

        int id = 0;
        int income = -1;
        long long amountKopecks = 0;

        try
        {
            std::size_t pos = 0;

            id = std::stoi(idText, &pos);

            if(pos != idText.size())
            {
                std::cout << "Ошибка: некорректный ID\n";
                canSave = false;
                continue;
            }

            pos = 0;

            income = std::stoi(incomeText, &pos);

            if(pos != incomeText.size())
            {
                std::cout << "Ошибка: некорректный тип операции\n";
                canSave = false;
                continue;
            }
        }
        catch(...)
        {
            std::cout << "Ошибка: повреждённая запись в файле\n";
            canSave = false;
            continue;
        }

        if(id <= 0)
        {
            std::cout << "Ошибка: некорректный ID\n";
            canSave = false;
            continue;
        }

        if(idExists(operations, id))
        {
            std::cout << "Такая операция уже есть\n";
            canSave = false;
            continue;
        }

        // Новый формат: K:125050 — сумма уже хранится в копейках.
        // Старый формат: 1250.50 — сумма хранится в рублях.

        if(amountText.rfind("K:", 0) == 0)
        {
            try
            {
                std::string kopecksText = amountText.substr(2);
                std::size_t pos = 0;

                amountKopecks = std::stoll(kopecksText, &pos);

                if(pos != kopecksText.size() || amountKopecks <= 0)
                {
                    std::cout << "Ошибка: некорректная сумма в копейках\n";
                    canSave = false;
                    continue;
                }
            }
            catch(...)
            {
                std::cout << "Ошибка: некорректная сумма в копейках\n";
                canSave = false;
                continue;
            }
        }
        else
        {
            if(!convertToKopecks(amountText, amountKopecks))
            {
                std::cout << "Ошибка: некорректная сумма в рублях\n";
                canSave = false;
                continue;
            }
        }

        if(income != 0 && income != 1)
        {
            std::cout << "Ошибка: некорректный тип операции\n";
            canSave = false;
            continue;
        }

        if(category.find_first_not_of(" \t\r\n") == std::string::npos)
        {
            std::cout << "Ошибка: некорректная категория\n";
            canSave = false;
            continue;
        }

        if(category.find(';') != std::string::npos)
        {
            std::cout << "Ошибка: некорректная категория\n";
            canSave = false;
            continue;
        }

        if(!validDate(date))
        {
            std::cout << "Ошибка: некорректная дата\n";
            canSave = false;
            continue;
        }

        Operation operation;

        operation.id = id;
        operation.amount = amountKopecks;
        operation.category = category;
        operation.date = date;
        operation.income = (income == 1);

        operations.push_back(operation);
    }

    if(inputFile.bad() || (inputFile.fail() && !inputFile.eof()))
    {
        std::cout << "Ошибка: произошёл сбой при чтении файла\n";
        canSave = false;
    }

    inputFile.close();

    return canSave;
}

void saveOperations(const std::vector<Operation>& operations, bool canSave)
{
    if(!canSave)
    {
        std::cout << "Сохранение отменено: исходный файл не будет перезаписан\n";
        return;
    }

    std::ofstream outputFile("Data.txt");

    if(!outputFile.is_open())
    {
        std::cout << "Ошибка создания файла\n";
        return;
    }

    for(std::size_t i = 0; i < operations.size(); i++)
    {
        outputFile << operations[i].id << ";";
        outputFile << "K:" << operations[i].amount << ";";
        outputFile << operations[i].category << ";";
        outputFile << operations[i].date << ";";
        outputFile << operations[i].income << "\n";
    }

    outputFile.close();

    if(!outputFile)
    {
        std::cout << "Ошибка при сохранении данных\n";
    }
}
