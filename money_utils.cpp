
#include "money_utils.h"

#include <string>
#include <cctype>
#include <climits>
#include <stdexcept>

bool convertToKopecks(const std::string& amountText, long long& result)
{
    std::size_t dotPosition = amountText.find('.');
    std::size_t commaPosition = amountText.find(',');

    if (dotPosition == std::string::npos &&
        commaPosition == std::string::npos)
    {
        if (amountText.empty())
        {
            return false;
        }

        for (char symbol : amountText)
        {
            if (!std::isdigit(static_cast<unsigned char>(symbol)))
            {
                return false;
            }
        }

        long long rubles;

        try
        {
            std::size_t processed = 0;
            rubles = std::stoll(amountText, &processed);

            if (processed != amountText.length())
            {
                return false;
            }
        }
        catch (const std::out_of_range&)
        {
            return false;
        }
        catch (const std::invalid_argument&)
        {
            return false;
        }

        if (rubles > LLONG_MAX / 100)
        {
            return false;
        }

        long long kopecks = rubles * 100;

        if (kopecks <= 0)
        {
            return false;
        }

        result = kopecks;
        return true;
    }

    if (dotPosition != std::string::npos &&
        commaPosition != std::string::npos)
    {
        return false;
    }

    std::size_t position;

    if (dotPosition != std::string::npos)
    {
        position = dotPosition;
    }
    else
    {
        position = commaPosition;
    }

    std::size_t secondDotPosition =
        amountText.find('.', position + 1);

    std::size_t secondCommaPosition =
        amountText.find(',', position + 1);

    if (secondDotPosition != std::string::npos ||
        secondCommaPosition != std::string::npos)
    {
        return false;
    }

    std::string rublesText = amountText.substr(0, position);
    std::string kopText = amountText.substr(position + 1);

    if (rublesText.empty() || kopText.empty())
    {
        return false;
    }

    if (kopText.length() > 2)
    {
        return false;
    }

    for (char symbol : rublesText)
    {
        if (!std::isdigit(static_cast<unsigned char>(symbol)))
        {
            return false;
        }
    }

    for (char symbol : kopText)
    {
        if (!std::isdigit(static_cast<unsigned char>(symbol)))
        {
            return false;
        }
    }

    long long rubles;
    long long kopecks;

    std::size_t processed = 0;

    try
    {
        rubles = std::stoll(rublesText, &processed);

        if (processed != rublesText.length())
        {
            return false;
        }

        processed = 0;

        kopecks = std::stoll(kopText, &processed);

        if (processed != kopText.length())
        {
            return false;
        }
    }
    catch (const std::out_of_range&)
    {
        return false;
    }
    catch (const std::invalid_argument&)
    {
        return false;
    }

    if (rubles > LLONG_MAX / 100)
    {
        return false;
    }

    if (kopText.length() == 1)
    {
        kopecks *= 10;
    }

    if (rubles * 100 > LLONG_MAX - kopecks)
    {
        return false;
    }

    long long totalKopecks = rubles * 100 + kopecks;

    if (totalKopecks <= 0)
    {
        return false;
    }

    result = totalKopecks;

    return true;
}


std::string convertToRubles(long long amount)
{
    bool negative = amount < 0;

    unsigned long long absoluteAmount;

    if(negative)
    {
        absoluteAmount = static_cast<unsigned long long>(-(amount + 1)) + 1;
    }
    else
    {
        absoluteAmount = static_cast<unsigned long long>(amount);
    }

    unsigned long long rubles = absoluteAmount / 100;
    unsigned long long kopecks = absoluteAmount % 100;

    std::string result;

    if(negative)
    {
        result += "-";
    }

    result += std::to_string(rubles);
    result += ".";

    if(kopecks < 10)
    {
        result += "0";
    }

    result += std::to_string(kopecks);

    return result;
}
