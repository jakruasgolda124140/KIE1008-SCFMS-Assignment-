// Test driver. Build with B_Multi subfolders, excluding the application's main.cpp.
#include "../B_Multi/Shared/MaintenanceSystem.h"
#include "../B_Multi/Shared/Validation.h"
#include "../B_Multi/Shared/Credentials.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>
using namespace std;

namespace {
void verify(bool condition, const string& message) {
    if (!condition) throw runtime_error(message);
}
template<class Action> void rejected(Action action) {
    try {
        action();
    } catch (const invalid_argument&) {
        return;
    }
    throw runtime_error("Expected rule rejection.");
}
void ok(const string& id, const string& fact) {
    cout << id << "\t" << fact << '\n';
}

void historyTests() {
    const ServiceHistory first{"2028-02-29", "R1", Status::New, Status::Pending, "Submitted"};
    HistoryList list;
    verify(list.empty() && list.lastStatus() == Status::New, "Bad initial history");
    list.append(first);
    auto edit = [&](const string& date, const string& note) {
        list.append({date, "R1", Status::Pending, Status::Pending, note});
    };
    edit(first.date, "Updated request details");
    rejected([&]{ edit("2028-02-28", "Earlier date"); });
    rejected([&]{ edit("2028-02-30", "Invalid date"); });
    rejected([&]{ edit(first.date, " "); });
    rejected([&]{ edit(first.date, "Two\nlines"); });
    rejected([&]{ list.append(first); });
    rejected([&]{ list.append({first.date, "T1", Status::Pending, Status::Completed, "Skipped assignment"}); });
    verify(list.size() == 2 && list.lastStatus() == Status::Pending, "Rejected entry changed history");
    ok("D13", "Same-day edits accepted, bad dates, notes and status changes rejected");

    HistoryList copy(list), assigned;
    assigned.append(first);
    assigned = list;
    list.clear();
    copy.append({"2028-03-01", "M001", Status::Pending, Status::InProgress, "Assigned to T1"});
    HistoryList moved(std::move(copy));
    list = std::move(assigned);
    verify(copy.empty() && assigned.empty() && list.size() == 2 && moved.size() == 3,
           "History ownership transfer failed");
    list.append({"2028-03-01", "R1", Status::Pending, Status::Cancelled, "Withdrawn"});
    moved.append({"2028-03-02", "T1", Status::InProgress, Status::Completed, "Repaired"});
    ostringstream output;
    moved.display(output);
    const string text = output.str();
    verify(text.find("Submitted") < text.find("Updated request details")
           && text.find("Updated request details") < text.find("Assigned to T1")
           && text.find("Assigned to T1") < text.find("T1 | In Progress -> Completed | Repaired")
           && text.find("T1 | In Progress -> Completed | Repaired") != string::npos && text.find("Withdrawn") == string::npos,
           "Displayed history out of order or shared across copies");
    ok("D14", "Independent copies, moved lists and ordered display verified");

    rejected([&]{ list.append({"2028-03-03", "R1", Status::Cancelled, Status::Pending, "Reopen"}); });
    rejected([&]{ moved.append({"2028-03-03", "T1", Status::Completed, Status::Completed, "Repeat"}); });
    list.clear();
    list.append(first);
    for (int i = 0; i < 20000; ++i) edit(first.date, "Updated request details");
    verify(list.size() == 20001, "Long history lost entries");
    list.clear();
    list.clear();
    list.append(first);
    verify(list.size() == 1 && list.lastStatus() == Status::Pending, "History reuse failed");
    ok("D15", "Closed states protected and a 20001-node list cleared and reused");
}
}

#ifdef SCFMS_COUNT_ALLOCATIONS
int domainTests() {
#else
int main() {
#endif
    try {
        PendingQueue q;
        rejected([&]{ q.front(); });
        rejected([&]{ q.dequeue(); });
        verify(!q.remove("X") && q.empty(), "Not empty");
        ok("D01", "Both empty operations threw and removal returned false");

        q.enqueue("A"); q.enqueue("B"); q.enqueue("C"); q.enqueue("D");
        verify(q.remove("B") && q.remove("D") && q.remove("A"), "Unlink failed");
        verify(q.front() == "C" && q.size() == 1 && q.remove("C"), "Wrong survivor");
        for (int i = 0; i < 10000; ++i) q.enqueue(to_string(i));
        for (int i = 0; i < 10000; ++i) {
            verify(q.front() == to_string(i), "Bad FIFO");
            q.dequeue();
        }
        verify(q.empty() && q.size() == 0, "Queue did not drain");
        ok("D02", "All unlink positions, refill and 10000 ordered dequeues passed");

        {
            HistoryList list;
            verify(list.size() == 0, "Nonempty new history");
            for (int i = 0; i < 10000; ++i)
                list.append({"2026-12-14", "T", Status::InProgress, Status::InProgress, to_string(i)});
            size_t i = 0;
            list.forEach([&](const ServiceHistory& e){ verify(e.notes == to_string(i++), "Out of order"); });
            verify(i == 10000 && list.size() == i, "Missing history nodes");
        }
        ok("D03", "Visited 10000 history nodes in order and destroyed the list");

        check::date("2000-02-29");
        check::date("2028-02-29");
        for (string value : {"1900-02-29","2100-02-29","2027-02-29","2026-04-31","2026-13-01",
                             "2026-00-01","2026-01-00","2026-2-03","2026-01-01x","abcd-xx-xx",""})
            rejected([&]{ check::date(value); });
        ok("D04","Two leap dates accepted and eleven invalid dates rejected");

        // RFC 7914 section 11, first 32 bytes of each output.
        verify(credentials::derive("passwd","salt",1)
               == "55ac046e56e3089fec1691c22544b605f94185216dde0465e68b9d57c20dacbc","Vector 1");
        verify(credentials::derive("Password","NaCl",80000)
               == "4ddcd8f60b98be21830cee5ef22701f9641a4418d04c0414aeff08876b34ab56","Vector 2");
        ok("D05","Matched both published PBKDF2 reference prefixes");

        MaintenanceSystem s;
        const string password = "demoPass9";
        auto login = [&](const string& id){ s.login(id, password); };
        auto add = [&](Role role, const string& id) {
            s.registerUser(role, id, "Demo Person", "user@demo.test", password);
        };
        auto submit = [&](const string& id){ s.submit(id,"South Lab","Lights","Flicker"); };
        s.bootstrap(password);
        rejected([&]{login("ghost");});
        rejected([&]{submit("BAD");});
        login("M001");
        rejected([&]{s.bootstrap(password);});
        rejected([&]{add(Role::Manager,"M2");});
        rejected([&]{s.removeUser("M001");});
        rejected([&]{s.removeUser("ghost");});
        rejected([&]{submit("BAD");});
        ok("D06","Unknown login, unsigned submission and manager bypasses rejected");

        add(Role::Requester,"R1"); add(Role::Requester,"R2");
        add(Role::Technician,"T1"); add(Role::Technician,"T2");
        rejected([&]{add(Role::Technician,"r1");});
        rejected([&]{s.login("M001","wrongPass");});
        rejected([&]{s.showUsers(cout);});
        login("R1");
        rejected([&]{add(Role::Technician,"T3");});
        rejected([&]{s.removeUser("R2");});
        rejected([&]{s.assignNext("T1","2026-01-01");});
        rejected([&]{s.setTarget("A","2026-01-01");});
        rejected([&]{s.showQueue(cout);});
        rejected([&]{s.complete("A","x");});
        ok("D07","Duplicate, stale login and non-manager operations rejected via API");

        submit("J9"); submit("J2"); submit("J1");
        rejected([&]{submit("j9");});
        rejected([&]{s.edit("J9","Location","Category","");});
        s.edit("J9","North Lab","Fan","Wobble");
        s.cancel("J2","Duplicate report");
        rejected([&]{s.cancel("J2","again");});
        rejected([&]{s.edit("J2","L","C","D");});
        rejected([&]{submit("J2");});
        verify(s.view("J2").status() == Status::Cancelled,"Cancellation lost");
        login("R2");
        rejected([&]{s.cancel("J9","Other user");});
        rejected([&]{s.edit("J9","X","Y","Z");});
        rejected([&]{s.view("J9");});
        ostringstream hidden;
        s.search(Field::Category, "fan", hidden);
        verify(hidden.str() == "Matches 0\n","Hidden job leaked");
        ok("D08","Cancelled ID reserved, edits guarded and private search empty");

        login("M001");
        rejected([&]{s.assignNext("T3","2026-01-01");});
        rejected([&]{s.assignNext("R1","2026-01-01");});
        rejected([&]{s.assignNext("T1","=");});
        rejected([&]{s.assignNext("T1","2026-02-29");});
        rejected([&]{s.setTarget("J2","2027-01-01");});
        verify(s.nextId() == "J9" && s.view("J9").status()==Status::Pending, "Lost head");
        ok("D09","Failed dispatches left J9 pending at the head");

        s.setTarget("j9","2028-02-29");
        verify(!s.view("J9").overdue("2028-02-29") && s.view("J9").overdue("2028-03-01")
               && !s.view("J1").overdue("2028-03-01"), "Wrong due boundary");
        verify(s.assignNext("T1","=") == "J9" && s.view("J9").target()=="2028-02-29","Lost target");
        verify(s.assignNext("T2","2030-05-01") == "J1", "Wrong head");
        rejected([&]{s.assignNext("T1","2028-01-01");});
        rejected([&]{s.removeUser("R1");});
        rejected([&]{s.removeUser("T1");});
        ok("D10","Due boundary correct, J9 then J1 assigned and linked deletions blocked");

        login("R1");
        rejected([&]{s.cancel("J1","Too late");});
        rejected([&]{s.edit("J9","L","C","D");});
        login("T2");
        rejected([&]{s.addProgress("J9","Wrong technician");});
        rejected([&]{s.complete("J9","Wrong technician");});
        rejected([&]{s.view("J9");});
        login("T1");
        rejected([&]{s.addProgress("J9","");});
        rejected([&]{s.complete("J9"," ");});
        s.addProgress("J9","Inspected");
        s.complete("J9","Repaired");
        rejected([&]{s.addProgress("J9","Reopen");});
        rejected([&]{s.complete("J9","Twice");});
        verify(s.view("J9").entries().size()==6 && !s.view("J9").overdue("2030-01-01"),
               "Incorrect completed history");
        ok("D11","Cross-user edits, blank notes and repeat completion blocked, six events retained");

        login("M001");
        rejected([&]{s.setTarget("J9","2031-05-02");});
        rejected([&]{s.assignNext("T1","2031-05-02");});
        rejected([&]{s.removeUser("T1");});
        ostringstream active, completed, workload;
        s.list(Filter::Active,active);
        s.list(Filter::Completed,completed);
        s.showUsers(workload);
        verify(active.str().find("[J1]")!=string::npos && active.str().find("Matches 1")!=string::npos
               && completed.str().find("[J9]")!=string::npos && completed.str().find("Matches 1")!=string::npos
               && workload.str().find("Open jobs 0")!=string::npos
               && workload.str().find("Open jobs 1")!=string::npos, "Incorrect lists");
        ok("D12","One active, one completed, technician loads 0 and 1, no closed dispatch");
        historyTests();
        return 0;
    } catch (const exception& error) {
        cerr << "TEST FAILED: " << error.what() << '\n';
        return 1;
    }
}
