#include <Conference.h>
std::set<size_t> Conference::conferences;
Conference::Conference(
    const Date &start_conference,
    const str &name,
    size_t max_place,
    const std::map<str, size_t> &statuses,
    const Date &end_registration
) : name(name), statuses(statuses), max_place(max_place)
{
    if (start_conference < end_registration) {
        std::cout << "Initialization failed: registration ends after the conference starts.\n";
        this->id = 0;
    }
    else if (start_conference < Date()) {
        std::cout << "Initialization failed: conference start date is in the past.\n";
        this->id = 0;
    }
    else if (end_registration < Date())
    {
        std::cout << "Initialization failed: registration end date is in the past.\n";
        this->id = 0;
    }
    else {
        this->end_registration = end_registration;
        this->start_conference = start_conference;
        do {
            this->id = random(1);
        } while (find_conference(this->id));
        this->conferences.insert(this->id);
    }
}

Conference::~Conference() {
    this->conferences.erase(this->id);
}

std::map<size_t, str> Conference::getAllUser() {
    return this->competitors;
}

void Conference::insertANewUser(User &u, const str& status)
{
    size_t user_id;
    if (!u.find_conference(this->id)){
        do {
            user_id = random(2);
        } while (find_competitors(user_id));
        this->competitors[user_id] = status;
        u.insertConferenceID(this->id, user_id);
    }
    else {
        this->competitors[u.getUserIDFromConference(this->id)] = status;
    }
}

void Conference::showAll() {
    if (this->competitors.empty()) {
        std::cout << "{}\n";
        return;
    }
    std::cout << "{ ";
    size_t i = 0;
    for (const auto& [k , v] : this->competitors)
    {
        i++;
        std::cout << "id: " << k << " status: " << v;
        if (i != this->competitors.size())
            std::cout << ", ";
        else
            std::cout << " }\n";
    }
}

bool Conference::places_fulled() {
    return this->competitors.size() == this->max_place;
}

void Conference::to_register(User& u, const str& status)
{
    if (Date() < end_registration && !this->places_fulled() && this->paying(u, status)) //
    {
        this->insertANewUser(u, status);
    }
}

size_t Conference::getPrice(const str& status) {
    return this->statuses[status];
}

void Conference::setPrice(const str& status, size_t price) {
    this->statuses[status] = price;
}

bool Conference::paying(User &u, const str& status, bool message)
{
    if (!find_status(status)) {
        if (message) std::cout << "The status \"" << status<< "\" is not exists!\n";
        return false;
    }
    return u.pay(this->statuses[status], message);
}

bool Conference::find_status(const str& status) {
    return this->statuses.find(status) != this->statuses.end();
}

bool Conference::find_competitors(size_t id)
{
    return this->competitors.find(id) != this->competitors.end();
}

bool Conference::find_conference(size_t id)
{
    return this->conferences.find(id) != this->conferences.end();
}

