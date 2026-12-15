#include "../Shared/Console.h"
using namespace std;

// Member 1's options 1 to 5. Return true only for changes that need saving.
bool Console::manager(int option) {
    switch (option) {
        case 1:
            out << "1 Technician   2 Requester\n";
            account(choice(1, 2) == 1 ? Role::Technician : Role::Requester);
            return true;
        case 2: system->removeUser(read("User ID to remove > ")); return true;
        case 3:
            out << "1 All requests   2 History   3 Search   4 Pending FIFO   5 Users and workloads\n";
            switch (choice(1, 5)) {
                case 1: system->list(Filter::All, out); break;
                case 2: history(); break;
                case 3: search(); break;
                case 4: system->showQueue(out); break;
                case 5: system->showUsers(out); break;
            }
            break;
        case 4: {
            string id = system->nextId();
            out << "Next in FIFO\n";
            showTarget(id);
            system->showUsers(out);
            string tech = read("Technician ID > ");
            string due = read("Target YYYY-MM-DD (= keeps an existing date) > ");
            system->assignNext(tech, due);
            showTarget(id);
            return true;
        }
        case 5:
            out << "1 Active   2 Completed   3 Overdue   4 Set target date\n";
            switch (choice(1, 4)) {
                case 1: system->list(Filter::Active, out); break;
                case 2: system->list(Filter::Completed, out); break;
                case 3: system->list(Filter::Overdue, out); break;
                case 4: {
                    string id = read("Request ID > ");
                    string due = read("Target YYYY-MM-DD > ");
                    system->setTarget(id, due);
                    showTarget(id);
                    return true;
                }
            }
            break;
    }
    return false;
}
