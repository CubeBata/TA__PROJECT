#pragma once
#include <Libraries.h>

class User
{
    std::map<size_t, size_t> Conference_ID;  // <conference ID, user ID>
    str name;
    size_t age;
    str contact;
    size_t balance;

public:
    User(
        const str &name, 
        size_t age, 
        const str &contact, 
        size_t balance = 0
    )
        : name(name), age(age), contact(contact), balance(balance) {}
    size_t getBalance();
    bool pay(size_t price, bool message = false);
    void setBalance(size_t b);
    size_t getUserIDFromConference(size_t conference);
    str getName();
    size_t getAGE();
    bool find_conference(size_t conference);
    void insertConferenceID(size_t conference, size_t userID);
    friend std::ostream &operator<<(std::ostream &os, const User &u);
};

std::ostream &operator<<(std::ostream &os, const User &u);