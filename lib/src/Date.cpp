#include <Date.h>

Date::Date()
{
    std::time_t now = std::time(nullptr);
    date = *std::localtime(&now);
}

Date::Date(size_t minute, size_t hour, size_t day, size_t month, size_t year)
{
    // 1. Start with current local time as the fallback
    std::time_t now = std::time(nullptr);
    date = *std::localtime(&now);
    date.tm_sec = 0;

    // 2. Override with provided values
    date.tm_min = minute;
    date.tm_hour = hour;

    if (day != 0)
        date.tm_mday = day;
    if (month != 0)
        date.tm_mon = month - 1;
    if (year != 0)
        date.tm_year = year - 1900;

    date.tm_isdst = -1;
    std::mktime(&date);
}

Date Date::operator=(const Date &other)
{
    if (this != &other)
    {                            // Self-assignment guard
        this->date = other.date; // Copies all tm fields at once
    }
    return *this;
}

bool Date::operator<(const Date &other) const
{
    // std::mktime принимает не-const указатель, поэтому делаем локальные копии
    std::tm copy1 = this->date;
    std::tm copy2 = other.date;

    return std::mktime(&copy1) < std::mktime(&copy2);
}

bool Date::operator>(const Date &other) const
{
    return other < *this;
}

bool Date::operator==(const Date &other) const
{
    std::tm copy1 = this->date;
    std::tm copy2 = other.date;

    return std::mktime(&copy1) == std::mktime(&copy2);
}

bool Date::operator!=(const Date &other) const
{
    return !(*this == other);
}

bool Date::operator<=(const Date &other) const
{
    return !(*this > other);
}

bool Date::operator>=(const Date &other) const
{
    return !(*this < other);
}
