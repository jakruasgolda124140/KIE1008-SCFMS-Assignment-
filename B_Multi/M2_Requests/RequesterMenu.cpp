#include "../Shared/Console.h"
using namespace std;

// Member 1's options 8 to 11. Updates keep the same request ID and queue position.
bool Console::requester(int option) {
    switch (option) {
        case 8:
        case 10: {
            string id = read("Request ID > ");
            string location = read("Campus location > ");
            string category = read("Problem category > ");
            string details = read("Description > ");
            if (option == 8) system->submit(id, location, category, details);
            else system->edit(id, location, category, details);
            showTarget(id);
            return true;
        }
        case 9:
            out << "1 My requests   2 History   3 Search my requests\n";
            switch (choice(1, 3)) {
                case 1: system->list(Filter::All, out); break;
                case 2: history(); break;
                case 3: search(); break;
            }
            break;
        case 11: {
            string id = read("Request ID > ");
            string reason = read("Cancellation reason > ");
            system->cancel(id, reason);
            showTarget(id);
            return true;
        }
    }
    return false;
}
