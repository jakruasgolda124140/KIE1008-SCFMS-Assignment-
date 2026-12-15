#ifndef SCFMS_PERSISTENCE_H
#define SCFMS_PERSISTENCE_H
#include "../Shared/MaintenanceSystem.h"
#include <filesystem>
#include <iosfwd>

// A snapshot includes every registry, every history node and the explicit FIFO.
class FileStore {
    std::filesystem::path primary, backup, temporary, damaged;
    std::string lastSaved;
    static std::string encode(const MaintenanceSystem& system);
    static std::unique_ptr<MaintenanceSystem> decode(const std::string& data);
    static void checkHistory(const MaintenanceSystem& system, const MaintenanceRequest& job);
    void stage(const std::string& bytes) const;
public:
    explicit FileStore(const std::filesystem::path& directory);
    const std::filesystem::path& path() const { return primary; }
    // A null result means a genuinely new database. A damaged file raises an error.
    std::unique_ptr<MaintenanceSystem> open(std::istream& in, std::ostream& out);
    void save(const MaintenanceSystem& system);
};
#endif
