#pragma once 
#include <User.h>
#include <Date.h>
class Conference{
    static std::set<size_t> conferences;
    Date start_conference;
    Date end_registration;
    size_t max_place;
    str name;
    size_t id;
    std::set<size_t> attended_users; // Stores IDs (badge codes) of those who came
    std::map<size_t, str> competitors;
    std::map<str, size_t> statuses;  // <status, price>
    bool paying(User &u, const str &status, bool message = false); //
    void insertANewUser(User &u, const str &status);
    bool find_status(const str& status);
    bool find_competitors(size_t id);
    bool find_conference(size_t id);

public:
    Conference(
        const Date &start_conference,
        const str &name,
        size_t max_place,
        const std::map<str, size_t> &statuses,
        const Date &end_registration
    );
    size_t getId();
    bool places_fulled();
    void setPrice(const str &status, size_t price);
    size_t getPrice(const str &status);
    void setAllPrices(const std::map<str, size_t>& prices);
    std::map<str, size_t> getAllPrices();
    std::map<size_t, str> getAllUser();
    void showAll();
    void to_register(User &u, const str &status); //
    bool checkIn(size_t badge_id, bool message = false);
    str getCertificate(size_t badge_id);
    ~Conference();
};
