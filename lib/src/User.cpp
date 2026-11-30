#include <User.h>


size_t User::getUserIDFromConference(size_t conference)
{
    return this->Conference_ID[conference];
}

str User::getName() {
    return this->name;
}

size_t User::getAGE()
{
    return this->age;
}


std::ostream &operator<<(std::ostream &os, const User &u)
{
    os << "{ Name: " << u.name <<
    ", Age: " << u.age << ", Contact: " << u.contact << " }";
    return os;
}

size_t User::getBalance() {
    return this->balance;
}

void User::setBalance(size_t b) {
    this->balance = b;
}

bool User::find_conference(size_t conference) {
    return this->Conference_ID.find(conference) != this->Conference_ID.end();
}

void User::insertConferenceID(size_t conference, size_t userID)
{
    this->Conference_ID[conference] = userID;
}

bool User::pay(size_t price, bool message)
{
    if (this->balance >= price) {
        this->balance-=price;
        if (message)
            std::cout << "-User \"" << this->name << "\" has expense " << price << "$. His balance is " << this->balance << "$.\n"; 
        return true;
    }
    if (message)
        std::cout << "-User \"" << this->name << "\" have a few of balance for pay " << price << "&\n";
    return false;
}