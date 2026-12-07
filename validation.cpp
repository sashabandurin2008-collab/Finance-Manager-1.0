#include "validation.h"
#include <cctype>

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
