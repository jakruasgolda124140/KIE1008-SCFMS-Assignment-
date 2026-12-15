#ifndef SCFMS_VALIDATION_H
#define SCFMS_VALIDATION_H
#include <string>

// A failed rule is recoverable at the menu. I/O failures are handled separately.
namespace check {
    void rule(bool ok, const std::string& message);
    void text(const std::string& value, const std::string& label, std::size_t limit);
    std::string upper(std::string value);
    std::string id(const std::string& raw);
    void email(const std::string& address);
    void date(const std::string& value);
    std::string today();
}
#endif
