#include "operations.h"
#include "validation.h"

#include <iostream>
#include <cmath>

bool idExists(const std::vector<Operation>& operations, int id){
    for(int i{}; i < operations.size(); i++)
    {
        if(operations[i].id == id )
        {
            return true;
        }
    }
    return false;
}

void vvodOperation(Operation& operation,const std::vector<Operation>& operations){

    std::cout << "Введите id: ";

    std::string input;
    std::size_t pos;
    int id = 0;

    while (true)
    {
        try
        {
            std::getline(std::cin >> std::ws, input);
            id = std::stoi(input,&pos);
        }
        catch(...)
        {
            std::cout << "Ошибка! Введите целое число: ";
            continue;
        }

        if(pos != input.size()){
             std::cout << "Ошибка! Введите только целое число: ";
            continue;
        }

        if (id <= 0)
            {
                std::cout << "ID должен быть больше нуля: ";
                continue;
            }

        if(idExists(operations,id))
        {
            std::cout << "Такая операция уже существует. Введите другой ID: ";
            continue;
        }
        operation.id = id;

        break;
    }

    double amount = 0;

    std::cout << "Введите сумму: ";
     while (true){

        try
        {
            std::getline(std::cin,input);
            amount = std::stod(input,&pos);
        }
        catch(...)
        {
            std::cout << "Ошибка! Введите корректную сумму: ";
            continue;
        }

         if(pos != input.size()){
             std::cout << "Ошибка! Введите корректное число: ";
            continue;
        }
        
        if (!std::isfinite(amount) || amount <= 0)
        {
            std::cout<<"Введите сумму больше нуля";
            continue;
        }
        operation.amount = amount;
        break;
    }

    std::cout << "Введите категорию: ";
    
    while(true)
    {
        std::getline(std::cin , operation.category);

        if(operation.category.find_first_not_of(" \t\r\n") == std::string::npos){
            std::cout<<"Введите категорию: ";
            continue;
        }

        if(operation.category.find(';') != std::string::npos)
        {
            std::cout << "Символ ; запрещён в категории\n";
            continue;
        }

        break;
    }

    std::cout << "Введите дату: ";

    while(true)
    {
        std::getline(std::cin,operation.date);

        if(!(validDate(operation.date)))
        {
            std::cout << "Неверная дата. Введите дату в формате ДД.ММ.ГГГГ: ";
            continue;
        }

        break;

    }

    int type;

    while (true) 
    {
        try
        {
            std::cout << "Введите 1 для дохода или 0 для расхода: ";
            std::getline(std::cin,input);
            type = std::stoi(input,&pos);
        }
        catch(...)
        {
            std::cout << "Ошибка! Введено некорректно ";
            continue;
        }

         if(pos != input.size()){
            std::cout << "Ошибка! Введено некорректно ";
            continue;
        }

        if (type != 0 && type != 1)
        {
            std::cout << "Ошибка! Введено некорректно ";
            continue;
        }

        break;
    }

    operation.income = (type == 1);
}

void deleteOperation(std::vector<Operation>& operations, int id){

    int index = 0;
    bool found = false;

    for(int i{}; i < operations.size(); i++){
        if(operations[i].id == id){
            index = i;
            found = true;
            break;
        }
    }

    if(found){
        operations.erase(operations.begin() + index);
    }
    else{
        std::cout << "Операция не найдена\n";
    }
}

void pokazOperation(const Operation& operation){
    std::cout << "\nНомер: " << operation.id << "\n";
    std::cout << "Сумма: " << operation.amount << "\n";
    std::cout << "Категория: " << operation.category << "\n";
    std::cout << "Дата: " << operation.date << "\n";
    std::cout << "Тип: " << (operation.income ? "Доход" : "Расход") << "\n";
}

int findOperationIndex(const std::vector<Operation>& operations, int id)
{
    for(int i{}; i < operations.size(); i ++)
    {
        if(operations[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

void editOperation(std::vector<Operation>& operations, int id)
{
    int index = findOperationIndex(operations, id);

    if(index == -1)
    {
        std::cout << "Операция не найдена\n";
        return;
    }

    int choice;
    std::string input;
    std::size_t pos;

    while(true)
    {
        std::cout << "\nЧто хотите изменить?\n";
        std::cout << "1. Сумму\n";
        std::cout << "2. Категорию\n";
        std::cout << "3. Дату\n";
        std::cout << "4. Тип операции\n";
        std::cout << "5. Вернуться в главное меню\n";

        while(true)
        {
            try
            {
                std::cout << "Ваш выбор: ";
                std::getline(std::cin, input);
                choice = std::stoi(input, &pos);
            }
            catch(...)
            {
                std::cout << "Ошибка! Введите целое число\n";
                continue;
            }

            if(pos != input.size())
            {
                std::cout << "В меню нет такого пункта\n";
                continue;
            }

            if(choice < 1 || choice > 5)
            {
                std::cout << "В меню нет такого пункта\n";
                continue;
            }

            break;
        }

        switch(choice)
        {
            case 1:
            {
                double newAmount;

                while(true)
                {
                    try
                    {
                        std::cout << "Введите новую сумму: ";
                        std::getline(std::cin, input);
                        newAmount = std::stod(input, &pos);
                    }
                    catch(...)
                    {
                        std::cout << "Ошибка! Введите корректное число\n";
                        continue;
                    }

                    if(pos != input.size())
                    {
                        std::cout << "Ошибка! Введите корректное число\n";
                        continue;
                    }

                    if(!std::isfinite(newAmount) || newAmount <= 0)
                    {
                        std::cout << "Введите сумму больше нуля\n";
                        continue;
                    }

                    break;
                }

                operations[index].amount = newAmount;
                std::cout << "Сумма операции успешно изменена\n";
                break;
            }

            case 2:
            {
                std::string newCategory;

                while(true)
                {
                    std::cout << "Введите новую категорию: ";
                    std::getline(std::cin ,newCategory);

                    if(newCategory.find_first_not_of(" \t\r\n") == std::string::npos)
                    {
                    std::cout << "Категория не может быть пустой\n";
                    continue;
                    }

                    if(newCategory.find(';') != std::string::npos)
                    {
                    std::cout << "Символ ; запрещён в категории\n";
                    continue;
                    }

                    break;

                }
                operations[index].category = newCategory;
                std::cout << "Категория успешно изменена\n";
                 break;
            }

            case 3:
            {
                std::string newDate;

                while(true)
                {
                    std::cout<<"Введите новую дату: ";
                    std::getline(std::cin,newDate);
                    
                    if(!(validDate(newDate)))
                    {
                        std::cout<<"Неверно введена дата: \n";
                        continue;
                    }

                    break;
                }
                operations[index].date = newDate;
                std::cout << "Дата успешно изменена\n";
                break;
            }

            case 4:
            {
                int newType;

                while (true) 
                {
                    try
                    {
                        std::cout << "Введите 1 для дохода или 0 для расхода: ";
                        std::getline(std::cin,input);
                        newType = std::stoi(input,&pos);
                    }
                    catch(...)
                    {
                        std::cout << "Ошибка! Введено некорректно  ";
                        continue;
                    }

                    if(pos != input.size())
                    {
                        std::cout << "Ошибка! Введено некорректно  ";
                        continue;
                    }

                    if (newType != 0 && newType != 1)
                    {
                    std::cout << "Ошибка! Введено некорректно  ";
                    continue;
                    }

                    break;
                }
                operations[index].income = newType;
                std::cout << "Тип операции успешно изменен\n";
                 break;
            }

            case 5:
                return;
        }
    }
}

void filterByCategory(const std::vector<Operation>& operations)
{
    std::string category;
    while(true)
    {
        std::cout << "Введите  категорию: ";
        std::getline(std::cin ,category);

        if(category.find_first_not_of(" \t\r\n") == std::string::npos)
        {
        std::cout << "Категория не может быть пустой\n";
        continue;
        }

        if(category.find(';') != std::string::npos)
        {
        std::cout << "Символ ; запрещён в категории\n";
        continue;
        }

        break;

    }

    bool found = false;

    for(int i{};  i < operations.size(); i++)
    {
        if(operations[i].category == category)
        {
            found = true;

            std::cout << "\nНомер: " << operations[i].id;
            std::cout << "\nСумма: " << operations[i].amount;
            std::cout << "\nКатегория: " << operations[i].category;
            std::cout << "\nДата: " << operations[i].date;
            std::cout << "\nТип: " << (operations[i].income ? "Доход" : "Расход") << "\n";
        }
    }   

    if(!found)
    {
        std::cout << "Операции с такой категорией не найдены\n";
    }
}

void filterByDate(const std::vector<Operation>& operations){
    
    std::string date;

    while(true)
    {
        std::cout<<"Введите  дату: ";
        std::getline(std::cin,date);
                    
        if(!(validDate(date)))
        {
            std::cout<<"Неверно введена дата: \n";
            continue;
        }

        break;
    }

    bool found = false;

    for(int i{};  i < operations.size(); i++)
    {
        if(operations[i].date == date)
        {
            found = true;

            std::cout << "\nНомер: " << operations[i].id;
            std::cout << "\nСумма: " << operations[i].amount;
            std::cout << "\nКатегория: " << operations[i].category;
            std::cout << "\nДата: " << operations[i].date;
            std::cout << "\nТип: " << (operations[i].income ? "Доход" : "Расход") << "\n";
        }
    }   

    if(!found)
    {
        std::cout << "Операции с такой датой не найдены\n";
    }
}