// Optional test-only executable for systems where LeakSanitizer cannot attach.
// Link with domain_tests.cpp and define SCFMS_COUNT_ALLOCATIONS. Never link into the app.
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <new>
using namespace std;
#ifdef SCFMS_COUNT_ALLOCATIONS
namespace {
size_t acquired = 0, released = 0;
}
void* operator new(size_t n) {
    void* p = malloc(n == 0 ? 1 : n);
    if (!p) throw bad_alloc();
    ++acquired;
    return p;
}
void* operator new[](size_t n) { return ::operator new(n); }
void operator delete(void* p) noexcept {
    if (p) ++released;
    free(p);
}
void operator delete[](void* p) noexcept { ::operator delete(p); }
void operator delete(void* p, size_t) noexcept { ::operator delete(p); }
void operator delete[](void* p, size_t) noexcept { ::operator delete(p); }
int domainTests();
int main() {
    const size_t beforeNew = acquired, beforeDelete = released;
    int result = domainTests();
    const size_t allocations = acquired - beforeNew, deletions = released - beforeDelete;
    printf("Ordinary C++ allocations %zu, releases %zu\n", allocations, deletions);
    return result == 0 && allocations == deletions ? 0 : 1;
}
#endif
