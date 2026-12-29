#ifndef PHONEBOOK_HPP
#define PHONEBOOK_HPP

#include "Contact.hpp"
#include <string>

class PhoneBook {
private:
    Contact contacts[8];
    int currentIndex;
    int totalContacts;

    std::string truncate(const std::string &str) const;
    void printColumn(const std::string &str) const;
    void displayAllContacts() const;

public:
    PhoneBook();
    void addContact();
    void searchContacts() const;
};

#endif
