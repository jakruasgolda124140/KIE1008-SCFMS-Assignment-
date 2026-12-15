#include "Credentials.h"
#include "../Shared/Validation.h"
#include <cstdint>
#include <random>
using namespace std;

// Self-contained C++17 so the class can compile offline without a crypto library.
// SHA-256 compression follows FIPS 180-4. PBKDF2 follows RFC 8018 section 5.2.
// This is a classroom example, not an audited authentication service.
namespace credentials {
namespace {
constexpr unsigned roundsForDemo = 10000;
uint32_t rotateRight(uint32_t x, unsigned n) {
    return (x >> n) | (x << (32 - n));
}

string hexBytes(const string& data) {
    const string digits = "0123456789abcdef";
    string out;
    for (unsigned char c : data) {
        out += digits[c >> 4];
        out += digits[c & 15];
    }
    return out;
}

string sha256(string data) {
    static const uint32_t k[64] = {
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
        0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
        0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
        0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
        0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
    };
    uint32_t h[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,
                     0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    uint64_t bits = static_cast<uint64_t>(data.size()) * 8;
    data += static_cast<char>(0x80);
    while (data.size() % 64 != 56) data += '\0';
    for (int j = 7; j >= 0; --j) data += static_cast<char>(bits >> (8 * j));

    for (size_t offset = 0; offset < data.size(); offset += 64) {
        uint32_t w[64] = {};
        for (size_t i = 0; i < 64; ++i)
            w[i / 4] = (w[i / 4] << 8) | static_cast<unsigned char>(data[offset + i]);
        for (int i = 16; i < 64; ++i) {
            uint32_t x = w[i - 15], y = w[i - 2];
            uint32_t s0 = rotateRight(x,7) ^ rotateRight(x,18) ^ (x >> 3);
            uint32_t s1 = rotateRight(y,17) ^ rotateRight(y,19) ^ (y >> 10);
            w[i] = w[i-16] + s0 + w[i-7] + s1;
        }
        uint32_t a=h[0], b=h[1], c=h[2], d=h[3], e=h[4], f=h[5], g=h[6], z=h[7];
        for (int i = 0; i < 64; ++i) {
            uint32_t s1 = rotateRight(e,6) ^ rotateRight(e,11) ^ rotateRight(e,25);
            uint32_t choose = (e & f) ^ (~e & g);
            uint32_t t1 = z + s1 + choose + k[i] + w[i];
            uint32_t s0 = rotateRight(a,2) ^ rotateRight(a,13) ^ rotateRight(a,22);
            uint32_t t2 = s0 + ((a & b) ^ (a & c) ^ (b & c));
            z=g; g=f; f=e; e=d+t1; d=c; c=b; b=a; a=t1+t2;
        }
        h[0]+=a; h[1]+=b; h[2]+=c; h[3]+=d; h[4]+=e; h[5]+=f; h[6]+=g; h[7]+=z;
    }
    string digest;
    for (uint32_t word : h)
        for (int j = 3; j >= 0; --j) digest += static_cast<char>(word >> (8 * j));
    return digest;
}
}

string checksum(const string& bytes) { return hexBytes(sha256(bytes)); }

// A single 32-byte PBKDF2 block. Each U value is an HMAC-SHA256 result.
string derive(const string& password, const string& salt, unsigned rounds) {
    check::rule(rounds > 0, "Invalid iteration count.");
    string key = password.size() > 64 ? sha256(password) : password;
    key.resize(64, '\0');
    string inner = key, outer = key;
    for (size_t i = 0; i < 64; ++i) {
        inner[i] ^= 0x36;
        outer[i] ^= 0x5c;
    }
    string u = salt + string("\0\0\0\1", 4);
    string result(32, '\0');
    for (unsigned i = 0; i < rounds; ++i) {
        u = sha256(outer + sha256(inner + u));
        for (size_t j = 0; j < result.size(); ++j) result[j] ^= u[j];
    }
    return hexBytes(result);
}

string create(const string& password) {
    check::text(password, "Passphrase", 64);
    check::rule(password.size() >= 8, "Use at least 8 characters for the passphrase.");
    random_device source;
    string bytes;
    for (int i = 0; i < 16; ++i) bytes += static_cast<char>(source() & 255u);
    string salt = hexBytes(bytes);
    return salt + derive(password, salt, roundsForDemo);
}

bool wellFormed(const string& stored) {
    return stored.size() == 96 && stored.find_first_not_of("0123456789abcdef") == string::npos;
}

bool matches(const string& password, const string& stored) {
    if (!wellFormed(stored) || password.size() < 8 || password.size() > 64) return false;
    return derive(password, stored.substr(0, 32), roundsForDemo) == stored.substr(32);
}
}
