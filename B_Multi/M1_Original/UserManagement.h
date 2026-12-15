#ifndef USERMANAGEMENT_H
#define USERMANAGEMENT_H

#include "Person.h"
#include <vector>
using namespace std;

class UserManagement {
private:
    FacilityManager manager;
    vector<Technician> technicians;
    vector<Requester> requesters;

public:
    UserManagement();

    const Person* findUser(string id) const;

    void registerUser(string managerID, string role,
                      string name, string id, string email);

    void removeUser(string managerID, string targetID);

    void saveUsers(string filename) const;
    void loadUsers(string filename);
};

#endif
