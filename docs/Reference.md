# KIE1008 | SCFMS reference project for Members 2–5

**Start with B_Multi/SCFMS_B_Multi.cbp.** Extract the entire folder before opening the project. Select GNU GCC and press F9. Choose a fictional first-run passphrase, then sign in as M001. No default password is shipped. Keep the original ZIP as a separate backup.

Use the table below for the current folder names. **SCFMS_Guide.pdf** covers the original setup, menus, full example, design, marking review and testing table. **Checklist.md** maps the brief to the implementation. **example/workflow.in** contains every line of the demonstration. Use it only in an empty test directory.

## Module review by member

See the [group allocation](../README.md) for current assignments. The folder numbers match the member numbers.

| Member | Folder in B_Multi | Scope | Suggested review |
|---|---|---|---|
| M1 | M1_Original | Person and UserManagement with row-by-row validation in loadUsers() | Confirm the user's role is checked at the menu and in service methods. Review Shared/Accounts.cpp and legacy import. |
| M2 | M2_Requests | Request data, validation, requester menu, private search, submission, edit and cancellation | Verify cancellation removes exactly one ID and rejected edits leave the history unchanged. |
| M3 | M3_Service | Linked list (`HistoryList.h` and `HistoryList.cpp`), technician menu, work notes, completion, job lists and saved-history validation | Inspect actor checks, time ordering by insertion and terminal states. |
| M4 | M4_Dispatch | FIFO queue (`PendingQueue.h` and `PendingQueue.cpp`), assignments, due dates, manager menu and open workload | Prove the queue keeps its order across a restart after an invalid assignment. |
| M5 | M5_Integration | Main console flow, persistence, optional import and recovery | Verify both builds, interrupt a form, test backup recovery and integrate reviewed changes. |
| All | Shared | MaintenanceSystem and Console interfaces, session adapter, credentials and field checks | Agree on interface changes before editing. Rerun the tests after integration. |

Use B_Multi/SCFMS_B_Multi.cbp for the group build. It includes the user classes and the integrated main.cpp. Keep standalone demonstration entry points, the test driver and Format A outside this build.

The original role choices are retained. Manager options 1–5, technician 6–7, requester 8–11 and logout 0 route through Person::displayMenu and Person::canChoose. After a successful change, wait for “Saved.” before closing. The full path appears at launch. Start one process per data directory. Only fictional accounts and repair records should be used.

## Requester changes from Member 2

Requester option 10 adapts the partial edit from Choo Guan Shiun’s handoff. Press Enter to keep a location, category or description. Leaving every value unchanged skips the history entry and save. The group version still uses the manager’s target date, moves the job to In Progress on assignment and records a cancellation reason. Its FIFO queue and history are stored with the request data in scfms.txt.

## Build without an IDE

Use GCC 9 or newer with C++17 filesystem support. Run these commands in the extracted SCFMS folder using Bash or another shell that expands wildcards. The applications themselves require only the standard library. Python is optional for maintenance and automated tests.

~~~sh
g++ -std=c++17 -Wall -Wextra -Wpedantic A_Single/main.cpp -o single
g++ -std=c++17 -Wall -Wextra -Wpedantic B_Multi/main.cpp B_Multi/*/*.cpp -o multi
mkdir demo
cd demo
../multi < ../example/workflow.in
../single
~~~

At this point log in as R01 with RequestDemo1. Enter 9, then 2, then J101 on separate lines. The completed record has five events. Enter 0 to log out and 0 again to exit. Return to the SCFMS folder for testing.

## Reproduce the tests

~~~sh
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic tests/domain_tests.cpp B_Multi/*/*.cpp -o domain
./domain
python3 tests/verify.py ./single ./multi
~~~

Use Python 3.8 or newer. On Windows, after building both projects in Code::Blocks in Debug, a Command Prompt in the SCFMS folder can run the console tests with the following command if Python is installed.

~~~bat
py tests\verify.py A_Single\bin\Debug\SCFMS.exe B_Multi\bin\Debug\SCFMS.exe
~~~

The test driver replaces the application entry point for method-level tests. The Python suite runs disposable databases in its own temporary directories. The included checks for past and future dates use 2000 and 2099 as boundaries.

For a separate allocation balance check, run the following in Bash. Its replacements for ordinary new and delete are test instrumentation. Keep them out of the application and sanitizer builds.

~~~sh
g++ -std=c++17 -DSCFMS_COUNT_ALLOCATIONS tests/domain_tests.cpp tests/allocation_counter.cpp B_Multi/*/*.cpp -o balance
./balance
~~~

For a GCC Linux sanitizer run, rebuild with the following flags. On machines supporting leak detection, enable it separately with ASAN_OPTIONS=detect_leaks=1. The test environment for this package blocked LeakSanitizer's thread attachment. The two sanitizers below ran with leak detection disabled.

~~~sh
flags="-std=c++17 -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie"
g++ $flags A_Single/main.cpp -o san_single
g++ $flags B_Multi/main.cpp B_Multi/*/*.cpp -o san_multi
g++ $flags tests/domain_tests.cpp B_Multi/*/*.cpp -o san_domain
ASAN_OPTIONS=detect_leaks=0:halt_on_error=1 ./san_domain
ASAN_OPTIONS=detect_leaks=0:halt_on_error=1 python3 tests/verify.py ./san_single ./san_multi
~~~

## Keep the two editions in sync

Edit B_Multi as the source of truth. Running python3 tests/assemble.py regenerates both project files and A_Single/main.cpp. Back up any custom project settings first. The script is specific to this folder layout and simple include guards. Review its output after adding conditional preprocessor directives or reorganizing files. Rebuild both editions and rerun the tests.

## Reading and verification references

- Official assignment PDF, KIE1008 Programming II, 2026/2027 Semester I, pages 1–3, supplied by the group.
- Group-supplied Assignment Prog II.zip, Person and UserManagement source files and original menu contract.
- [Code::Blocks user manual](https://www.codeblocks.org/docs/manual_codeblocks_en.pdf) for project targets and execution working directories.
- [GCC C++ standards support](https://gcc.gnu.org/projects/cxx-status.html) and [GCC 9 library changes](https://gcc.gnu.org/gcc-9/changes.html) for the language flag and filesystem linkage.
- [RFC 7914, section 11](https://www.rfc-editor.org/rfc/rfc7914.html#section-11) for both PBKDF2-HMAC-SHA-256 reference outputs used in D05.

These resources help verify the implementation. Keep evidence of your own design decisions and testing for the assessed work.
