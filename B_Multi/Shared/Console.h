#ifndef SCFMS_CONSOLE_H
#define SCFMS_CONSOLE_H
#include "../M5_Integration/Persistence.h"
#include <iosfwd>

class Console {
    std::istream& in;
    std::ostream& out;
    FileStore store;
    std::unique_ptr<MaintenanceSystem> system;

    std::string read(const std::string& prompt);
    int choice(int first, int last);
    void account(Role role);
    void importLegacyUsers();
    void search();
    void history();
    void showTarget(const std::string& id);
    bool manager(int option);
    bool requester(int option);
    bool technician(int option);
    void session();
public:
    Console(std::istream& input, std::ostream& output);
    void run();
};

int runConsole(std::istream& input, std::ostream& output);
#endif
