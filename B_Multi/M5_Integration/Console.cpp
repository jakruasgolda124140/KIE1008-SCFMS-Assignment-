#include "../Shared/Console.h"
#include "Persistence.h"
#include "../Shared/Validation.h"
#include <iostream>
#include <stdexcept>
using namespace std;

namespace {
struct EndOfInput {};

}

// Read complete lines so invalid numeric input cannot poison the next menu.
string Console::read(const string& prompt) {
    out << prompt << flush;
    string value;
    if (!getline(in, value)) {
        if (in.eof()) throw EndOfInput{};
        throw runtime_error("Console input failed.");
    }
    if (!value.empty() && value.back() == '\r') value.pop_back();
    check::rule(value.size() <= 500, "Input too long.");
    return value;
}

int Console::choice(int first, int last) {
    string raw = read("Choice > ");
    check::rule(!raw.empty() && raw.size() <= 2 && raw.find_first_not_of("0123456789")
                == string::npos, "Enter a menu number.");
    int number = stoi(raw);
    check::rule(first <= number && number <= last, "Invalid menu selection.");
    return number;
}

void Console::account(Role role) {
    string name = read("Full name > ");
    string id = read("User ID > ");
    string email = read("Email > ");
    string password = read("Demo passphrase (8-64 bytes, visible) > ");
    system->registerUser(role, id, name, email, password);
}

void Console::search() {
    out << "1 Exact request ID   2 Location contains   3 Category contains\n";
    int field = choice(1, 3);
    Field by = field == 1 ? Field::Id : field == 2 ? Field::Location : Field::Category;
    system->search(by, read("Search > "), out);
}

void Console::history() {
    system->view(read("Request ID > ")).display(out, check::today(), true);
}

void Console::showTarget(const string& id) {
    system->view(id).display(out, check::today(), false);
}

void Console::session() {
    for (;;) {
        const Person& user = system->current();
        bool changed = false;
        try {
            user.displayMenu(); // Runtime dispatch through a Person reference.
            int option = choice(0, 11);
            if (option == 0) {
                system->logout();
                return;
            }
            check::rule(user.canChoose(option), "That option is unavailable for your role.");
            switch (roleOf(user)) {
                case Role::Manager:    changed = manager(option); break;
                case Role::Requester:  changed = requester(option); break;
                case Role::Technician: changed = technician(option); break;
            }
        } catch (const invalid_argument& error) {
            out << "Error: " << error.what() << '\n';
            continue;
        }
        if (changed) {
            store.save(*system);
            out << "Saved.\n";
        }
    }
}

Console::Console(istream& input, ostream& output)
    : in(input), out(output), store(filesystem::current_path()) {}

void Console::run() {
    out << "SMART CAMPUS FACILITY MAINTENANCE SYSTEM\n"
        << "Data file: " << store.path().string() << "\nLocal date: " << check::today()
        << "\nUse fictional data only. Console passphrases are visible.\n";
    system = store.open(in, out);
    if (!system) {
        system = make_unique<MaintenanceSystem>();
        out << "First run | Campus Manager (M001)\n";
        for (;;) {
            try {
                string passphrase = read("Set M001 demo passphrase (8-64 bytes) > ");
                system->bootstrap(passphrase);
                system->login("M001", passphrase);
                break;
            } catch (const invalid_argument& error) {
                out << "Error: " << error.what() << "\nRe-enter the passphrase.\n";
            }
        }
        importLegacyUsers();
        system->logout();
        store.save(*system);
        out << "Manager saved. Log in to continue.\n";
    }
    for (;;) {
        try {
            string id = read("\nEnter user ID (0 to exit) > ");
            if (id == "0") return;
            string password = read("Passphrase > ");
            system->login(id, password);
            out << "Welcome, " << system->current().getName() << "!\n";
        } catch (const invalid_argument& error) {
            out << "Error: " << error.what() << '\n';
            continue;
        }
        session();
    }
}

int runConsole(istream& input, ostream& output) {
    try {
        Console(input, output).run();
    } catch (const EndOfInput&) {
        output << "\nInput ended. Incomplete action discarded.\n";
    } catch (const exception& error) {
        // Do not let a failed save become an apparently successful session.
        output << "\nStopped: " << error.what()
               << "\nAn unconfirmed change may be lost. Check the data folder before restarting.\n";
        return 1;
    }
    output << "Goodbye.\n";
    return 0;
}
