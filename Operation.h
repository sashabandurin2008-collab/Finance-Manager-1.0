#pragma once

#include <string>

struct Operation
{
    int id = 0;
    long long amount = 0;
    std::string category;
    std::string date;
    bool income = false;
    std::string purchaseReason = "Не указана";
    bool necessary = true;
};
