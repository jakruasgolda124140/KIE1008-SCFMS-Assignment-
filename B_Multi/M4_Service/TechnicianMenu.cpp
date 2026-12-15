#include "../Shared/Console.h"
using namespace std;

// Member 1's options 6 and 7.
bool Console::technician(int option) {
    if (option == 6) {
        out << "1 My jobs   2 History   3 Overdue   4 Search my jobs\n";
        switch (choice(1, 4)) {
            case 1: system->list(Filter::All, out); break;
            case 2: history(); break;
            case 3: system->list(Filter::Overdue, out); break;
            case 4: search(); break;
        }
        return false;
    }
    out << "1 Add progress note   2 Complete job\n";
    int update = choice(1, 2);
    string id = read("Request ID > ");
    string notes = read(update == 1 ? "Progress notes > " : "Final repair notes > ");
    if (update == 1) system->addProgress(id, notes);
    else system->complete(id, notes);
    showTarget(id);
    return true;
}
