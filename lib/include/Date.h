#pragma once
#include <Libraries.h>

struct Date 
{
    bool operator<(const Date &other) const;
    bool operator>(const Date &other) const;
    bool operator==(const Date &other) const;
    bool operator!=(const Date &other) const;
    bool operator<=(const Date &other) const;
    bool operator>=(const Date &other) const;
    Date(size_t minute, size_t hour, size_t day = 0, size_t month =0, size_t year = 0);
    Date();
    Date operator= (const Date& other);
private:
    std::tm date = {};
};