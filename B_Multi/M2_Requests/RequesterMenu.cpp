#include "../Shared/Console.h"
#include "../Shared/Validation.h"
using namespace std;

// Requester options 8 to 11. Updates keep the same request ID and queue position.
bool Console::requester(int option) {
    switch (option) {
        case 8: {
            string id = read("Request ID > ");
            string location = read("Campus location > ");
            string category = read("Problem category > ");
            string details = read("Description > ");
            system->submit(id, location, category, details);
            showTarget(id);
            return true;
        }
        case 10: {
            string id = read("Request ID > ");
            // Check ownership before showing any saved values.
            const MaintenanceRequest& job = system->view(id);
            check::rule(job.status() == Status::Pending, "Only a pending request can be edited.");
            out << "Press Enter to keep the current value.\n";
            string location = read("Campus location [" + job.location() + "] > ");
            string category = read("Problem category [" + job.category() + "] > ");
            string details = read("Description [" + job.details() + "] > ");
            if (location.empty()) location = job.location();
            if (category.empty()) category = job.category();
            if (details.empty()) details = job.details();
            if (location == job.location() && category == job.category() && details == job.details()) {
                out << "No changes made.\n";
                return false;
            }
            system->edit(id, location, category, details);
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
