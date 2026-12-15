#include "Validation.h"
#include <ctime>
#include <stdexcept>
using namespace std;

namespace check {
void rule(bool ok, const string& message) {
    if (!ok) throw invalid_argument(message);
}

void text(const string& value, const string& label, size_t limit) {
    rule(!value.empty() && value.size() <= limit, label + " must contain 1 to "
         + to_string(limit) + " bytes.");
    rule(value.front() != ' ' && value.back() != ' ', label + " has outer spaces.");
    for (unsigned char c : value)
        rule(c >= 32 && c != 127, label + " contains a control character.");
}

string upper(string value) {
    for (char& c : value)
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    return value;
}

// IDs are case-insensitive. Normalize before lookup, comparison and storage.
string id(const string& raw) {
    text(raw, "ID", 20);
    string value = upper(raw);
    for (char c : value)
        rule((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_',
             "ID accepts only letters A-Z, digits, hyphens and underscores.");
    rule(value.find_first_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789") != string::npos,
         "ID needs at least one letter or digit.");
    return value;
}

// Basic campus-style email check. It does not try to verify delivery.
void email(const string& address) {
    text(address, "Email", 120);
    size_t at = address.find('@'), dot = address.rfind('.');
    rule(at != string::npos && at > 0 && at == address.rfind('@')
         && dot != string::npos && dot > at + 1 && dot + 1 < address.size()
         && address.find(' ') == string::npos && address.find("..") == string::npos
         && address.front() != '.' && address[at - 1] != '.' && address[at + 1] != '.',
         "Enter an email such as name@campus.test.");
}

// Fixed-width ISO dates can be compared lexicographically after validation.
void date(const string& value) {
    const string error = "Invalid date. Use YYYY-MM-DD (1900-9999).";
    rule(value.size() == 10 && value[4] == '-' && value[7] == '-', error);
    for (size_t i = 0; i < value.size(); ++i)
        if (i != 4 && i != 7) rule(value[i] >= '0' && value[i] <= '9', error);
    int year = stoi(value.substr(0, 4));
    int month = stoi(value.substr(5, 2));
    int day = stoi(value.substr(8, 2));
    rule(year >= 1900 && month >= 1 && month <= 12, error);
    const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    int last = days[month - 1] + ((leap && month == 2) ? 1 : 0);
    rule(day >= 1 && day <= last, error);
}

string today() {
    time_t timestamp = time(nullptr);
    const tm* local = localtime(&timestamp);
    char buffer[11];
    if (!local || !strftime(buffer, sizeof(buffer), "%Y-%m-%d", local))
        throw runtime_error("Cannot read local date.");
    date(buffer);
    return buffer;
}
}
