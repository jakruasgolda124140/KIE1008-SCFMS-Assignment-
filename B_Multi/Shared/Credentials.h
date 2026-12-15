#ifndef SCFMS_CREDENTIALS_H
#define SCFMS_CREDENTIALS_H
#include <string>

// Isolated teaching implementation. Use only fictional accounts and passphrases.
namespace credentials {
    std::string checksum(const std::string& bytes);
    std::string derive(const std::string& password, const std::string& salt, unsigned rounds);
    std::string create(const std::string& password);
    bool wellFormed(const std::string& stored);
    bool matches(const std::string& password, const std::string& stored);
}
#endif
