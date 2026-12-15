#ifndef PERSON_H
#define PERSON_H

#include <string>
using namespace std;

class Person {
private:
    string name;
    string id;
    string email;
    string role;

public:
    Person(string name, string id, string email, string role);

    string getName() const;
    string getID() const;
    string getEmail() const;
    string getRole() const;

    virtual void displayMenu() const = 0;
    virtual bool canChoose(int choice) const = 0;
    virtual ~Person() = default;
};

class FacilityManager : public Person {
public:
    FacilityManager(string name, string id, string email);

    void displayMenu() const override;
    bool canChoose(int choice) const override;
};

class Technician : public Person {
public:
    Technician(string name, string id, string email);

    void displayMenu() const override;
    bool canChoose(int choice) const override;
};

class Requester : public Person {
public:
    Requester(string name, string id, string email);

    void displayMenu() const override;
    bool canChoose(int choice) const override;
};

#endif
