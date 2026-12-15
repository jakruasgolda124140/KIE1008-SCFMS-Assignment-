#include "Person.h"
#include <iostream>
using namespace std;

// ---------- Person ----------

Person::Person(string name, string id, string email, string role) {
    this->name = name;
    this->id = id;
    this->email = email;
    this->role = role;
}

string Person::getName() const {
    return name;
}

string Person::getID() const {
    return id;
}

string Person::getEmail() const {
    return email;
}

string Person::getRole() const {
    return role;
}

// ---------- Facility Manager ----------

FacilityManager::FacilityManager(string name, string id, string email)
    : Person(name, id, email, "Facility Manager") {
}

void FacilityManager::displayMenu() const {
    cout << "\n--- Facility Manager Menu ---\n";
    cout << "1. Register a user\n";
    cout << "2. Remove a user\n";
    cout << "3. Review and search maintenance requests\n";
    cout << "4. Assign the next pending request\n";
    cout << "5. View jobs, target dates and overdue requests\n";
    cout << "0. Log out\n";
}

bool FacilityManager::canChoose(int choice) const {
    return choice >= 1 && choice <= 5;
}

// ---------- Technician ----------

Technician::Technician(string name, string id, string email)
    : Person(name, id, email, "Technician") {
}

void Technician::displayMenu() const {
    cout << "\n--- Technician Menu ---\n";
    cout << "6. View my assigned jobs\n";
    cout << "7. Update job status and enter repair notes\n";
    cout << "0. Log out\n";
}

bool Technician::canChoose(int choice) const {
    return choice == 6 || choice == 7;
}

// ---------- Requester ----------

Requester::Requester(string name, string id, string email)
    : Person(name, id, email, "Requester") {
}

void Requester::displayMenu() const {
    cout << "\n--- Requester Menu ---\n";
    cout << "8. Submit a maintenance request\n";
    cout << "9. View my requests and their status\n";
    cout << "10. Update my request\n";
    cout << "11. Cancel my request\n";
    cout << "0. Log out\n";
}

bool Requester::canChoose(int choice) const {
    return choice >= 8 && choice <= 11;
}
