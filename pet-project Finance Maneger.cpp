#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <cmath>
#include <fstream>
#include <sstream>
#include <filesystem>

struct Operation
{
    int id;
    double amount;
    std::string category;
    std::string date;
    bool income;
};

double raschetBalansa(const std::vector<Operation>& operations){
    double balance = 0;

    for(int i{}; i < operations.size(); i++){
        if(operations[i].income){
            balance += operations[i].amount;
        }
        else{
            balance -= operations[i].amount;
        }
    }

    return balance;
}

double raschetDohoda(const std::vector<Operation>& operations){
    double totalIncome = 0;

    for(int i{}; i < operations.size(); i++){
        if(operations[i].income){
            totalIncome += operations[i].amount;
        }
    }

    return totalIncome;
}

int poluchitKolichestvoDohodnyhOperaciy(const std::vector<Operation>& operations){
    int incomeCount = 0;

    for(int i{}; i < operations.size(); i++){
        if(operations[i].income){
            incomeCount++;
        }
    }

    return incomeCount;
}

double raschetRashod(const std::vector<Operation>& operations){
    double totalExpense = 0;

    for(int i{}; i < operations.size(); i++){
        if(!operations[i].income){
            totalExpense += operations[i].amount;
        }
    }

    return totalExpense;
}

int poluchitKolichestvoRashodnyhOperaciy(const std::vector<Operation>& operations){
    int expenseCount = 0;

    for(int i{}; i < operations.size(); i++){
        if(!operations[i].income){
            expenseCount++;
        }
    }

    return expenseCount;
}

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

bool validDate(const std::string& date)
{
    if(date.size() != 10)
        return false;

    if(date[2] != '.' || date[5] != '.')
        return false;

    if(!(std::isdigit(static_cast<unsigned char>(date[0])) &&
     std::isdigit(static_cast<unsigned char>(date[1])) &&
     std::isdigit(static_cast<unsigned char>(date[3])) &&
     std::isdigit(static_cast<unsigned char>(date[4])) &&
     std::isdigit(static_cast<unsigned char>(date[6])) &&
     std::isdigit(static_cast<unsigned char>(date[7])) &&
     std::isdigit(static_cast<unsigned char>(date[8])) &&
     std::isdigit(static_cast<unsigned char>(date[9]))))
        return false;

    int day = std::stoi(date.substr(0, 2));
    int month = std::stoi(date.substr(3, 2));
    int year = std::stoi(date.substr(6, 4));

    if(month < 1 || month > 12)
        return false;

    if(year < 1)
        return false;

    bool isLeapYear = (year % 400 == 0) ||
                      (year % 4 == 0 && year % 100 != 0);

    int daysInMonth;

    switch(month)
    {
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12:
            daysInMonth = 31;
            break;

        case 4:
        case 6:
        case 9:
        case 11:
            daysInMonth = 30;
            break;

        case 2:
            daysInMonth = isLeapYear ? 29 : 28;
            break;
        default:
            return false;
    }

    if(day < 1 || day > daysInMonth)
        return false;

    return true;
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

int main()
{
   std::vector<Operation> operations;
    int choice = 0;

    std::error_code fileError;
    bool fileExists = std::filesystem::exists("Data.txt", fileError);
    bool canSave = true;

    if(fileError)
    {
        std::cout << "Ошибка: не удалось проверить существование файла\n";
        canSave = false;
    }
    else if(!fileExists)
    {
        std::cout << "Файл пока не найден, начинаем с пустого списка\n";
    }
    else
    {
        std::ifstream inputFile("Data.txt");

        if(!inputFile.is_open())
        {
            std::cout << "Ошибка: файл существует, но его не удалось открыть\n";
            canSave = false;
        }
        else
        {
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

                int id;
                double amount;
                int income;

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
                    amount = std::stod(amountText, &pos);

                    if(pos != amountText.size())
                    {
                        std::cout << "Ошибка: некорректная сумма\n";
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

                if(!std::isfinite(amount) || amount <= 0)
                {
                    std::cout << "Ошибка: некорректная сумма\n";
                    canSave = false;
                    continue;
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

                if(!validDate(date))
                {
                    std::cout << "Ошибка: некорректная дата\n";
                    canSave = false;
                    continue;
                }

                Operation operation;

                operation.id = id;
                operation.amount = amount;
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
        }
    }

    while(choice != 10){
        std::cout << "\n----------------------------\n";
        std::cout<<"===== FINANCE MANAGER =====\n";
        std::cout<<"1. Добавить операцию\n";
        std::cout<<"2. Показать операции\n";
        std::cout<<"3. Посчитать баланс\n";
        std::cout<<"4. Посчитать доходы\n";
        std::cout<<"5. Посчитать расходы\n";
        std::cout<<"6. Удалить операцию\n";
        std::cout<<"7. Редактировать операцию\n";
        std::cout << "8. Фильтр по категории\n";
        std::cout << "9. Фильтр по дате\n";
        std::cout << "10. Выход\n";

        std::string input;
        std::size_t pos;

     while (true){

        try
        {
            std::getline(std::cin,input);
            choice = std::stoi(input,&pos);
        }
        catch(...)
        {
            std::cout << "В меню нет такого пункта ";
            continue;
        }

         if(pos != input.size()){
             std::cout << "В меню нет такого пункта ";
            continue;
        }

        if(choice < 1 || choice > 10){
             std::cout << "В меню нет такого пункта ";
            continue;
        }

        break;

     }
        
        std::cout<<"Ваш выбор: "<<choice<<"\n";

            switch (choice)
    {
        case 1:
        {
            Operation operation;
            vvodOperation(operation,operations);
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
                    for (int i{}; i < operations.size(); i++)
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
            std::cout << "Количество доходных операций: "<< poluchitKolichestvoDohodnyhOperaciy(operations) << "\n";
            break;

        case 5:
            std::cout << "Расходы: " << raschetRashod(operations) << "\n";
            std::cout << "Количество расходных операций: "<< poluchitKolichestvoRashodnyhOperaciy(operations) << "\n";
            break;

        case 6:
        {
            int id;
            while(true)
            {
                try
                {
                    std::cout << "Введите ID операции для удаления: ";
                    std::getline(std::cin,input);
                    id = std::stoi(input,&pos);
                }
                catch(...)
                {
                    std::cout <<"Неверно введен ID";
                    continue;
                }

                if(pos != input.size())
                {
                    std::cout <<"Неверно введен ID";
                    continue;
                }

                if(id <= 0 )
                {
                    std::cout <<"Неверно введен ID";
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
                    std::getline(std::cin,input);
                    id = std::stoi(input,&pos);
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

            editOperation(operations,id);
            break;
        }
        case 8:
        {
            filterByCategory(operations);
            break;
        }

        case 9:
        {
            filterByDate(operations);
            break;
        }

         case 10:
            std::cout << "\nВыход из программы\n";
            break;
        
        

        default:
            std::cout << "Неверный ввод\n";
            break;
    }
}
   if(canSave)
    {
        std::ofstream outputFile("Data.txt");

        if(!outputFile)
        {
            std::cout << "Ошибка создания файла\n";
        }
        else
        {
            for(int i{}; i < operations.size(); i++)
            {
                outputFile << operations[i].id << ";";
                outputFile << operations[i].amount << ";";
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
    }
    else
    {
        std::cout << "Сохранение отменено: исходный файл не будет перезаписан\n";
    }
    return 0;
}