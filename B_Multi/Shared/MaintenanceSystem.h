#ifndef SCFMS_MAINTENANCE_SYSTEM_H
#define SCFMS_MAINTENANCE_SYSTEM_H
#include "../M2_Requests/MaintenanceRequest.h"
#include "../M1_Original/UserManagement.h"
#include "../M3_Dispatch/PendingQueue.h"
#include <map>
#include <memory>
#include <vector>

enum class Role { Manager, Technician, Requester };
Role roleOf(const Person& user);
enum class Filter { All, Active, Completed, Overdue };
enum class Field { Id, Location, Category };

class MaintenanceSystem {
    friend class FileStore;
    const std::string managerId = "M001";
    UserManagement users;
    std::map<std::string, std::string> verifiers;
    std::vector<std::unique_ptr<MaintenanceRequest>> requests;
    PendingQueue pending;
    std::string sessionId;

    // Lookup results borrow from the registries. Only the registries own objects.
    const Person* findUser(const std::string& id) const;
    MaintenanceRequest* findRequest(const std::string& id) const;
    void addAccount(Role role, const std::string& id, const std::string& name,
                    const std::string& email, const std::string& verifier);
    const Person& requireRole(Role role) const;
    bool canRead(const Person& user, const MaintenanceRequest& job) const;
    MaintenanceRequest& accessible(const std::string& id) const;
public:
    void bootstrap(const std::string& passphrase);
    void login(const std::string& id, const std::string& passphrase);
    void logout() { sessionId.clear(); }
    const Person& current() const;
    void registerUser(Role role, const std::string& id, const std::string& name,
                      const std::string& email, const std::string& passphrase);
    void removeUser(const std::string& id);
    void showUsers(std::ostream& out) const;
    void showQueue(std::ostream& out) const;
    std::string nextId() const;
    std::string assignNext(const std::string& technician, const std::string& target);
    void setTarget(const std::string& id, const std::string& target);
    void submit(const std::string& id, const std::string& location,
                const std::string& category, const std::string& details);
    void edit(const std::string& id, const std::string& location,
              const std::string& category, const std::string& details);
    void cancel(const std::string& id, const std::string& reason);
    void addProgress(const std::string& id, const std::string& notes);
    void complete(const std::string& id, const std::string& repairs);
    const MaintenanceRequest& view(const std::string& id) const;
    void list(Filter filter, std::ostream& out) const;
    void search(Field field, const std::string& query, std::ostream& out) const;
};
#endif
