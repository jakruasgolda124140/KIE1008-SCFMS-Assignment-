# KIE1008-SCFMS

Smart Campus Facility Maintenance System • Universiti Malaya • Programming II • C++17

**Develop in B_Multi.** Start from the supplied reference code. Each member should review, implement, explain and test their changes. Record actual contributions in pull requests and the report.

| Member | Owner | Folder inside B_Multi | Responsibility | Report | Suggested branch |
|---|---|---|---|---|---|
| M1 | Tang Ka Yiek | M1_Original | Users, OOP and role menus | §§2–3 · T01 | feature/user-management |
| M2 | Choo Guan Shiun | M2_Requests | Maintenance requests and search | §§1, 4 · T02 | feature/requests |
| M3 | Lim Chin Hong | M3_Service | Linked list, service history and technician actions | §5 · T03 | feature/history |
| M4 | Solomon Tan Chung Ren | M4_Dispatch | FIFO queue, technician assignment and target dates | §6 · T04 | feature/queue |
| M5 | Siow Jing Yu | M5_Integration | Console, file I/O, error handling and integration | §§7, 11 · T05 | feature/integration |

M3 implements the linked list in [HistoryList.h](B_Multi/M3_Service/HistoryList.h) and [HistoryList.cpp](B_Multi/M3_Service/HistoryList.cpp). M4 implements the FIFO queue in [PendingQueue.h](B_Multi/M4_Dispatch/PendingQueue.h) and [PendingQueue.cpp](B_Multi/M4_Dispatch/PendingQueue.cpp).

Coordinate changes to Shared and B_Multi/main.cpp with Jonathan. Keep one application entry point per build.

## First run

- Code::Blocks users can open B_Multi/SCFMS_B_Multi.cbp, rebuild and press F9.
- VS Code users should open this whole folder with g++ on PATH (GCC 9 or newer). Press Ctrl+Shift+B. Run `./scfms.exe` in Windows PowerShell or `./scfms` on Linux. Restart VS Code if you just changed PATH.
- On a fresh run, set a fictional 8–64 byte passphrase and log in as M001. Register a technician and requester before submitting a job. Data is local to the working directory. Keep real passwords and personal records out of this project.

## How to contribute

1. Pull the latest main and create your feature branch. Keep edits focused on one task.
2. Build the group project. Test a successful action and a rejected action. Record the expected and observed results.
3. Push your branch and open a pull request into main. Ask a teammate to review. Jonathan coordinates merges after checks pass.
4. A_Single is a generated snapshot. After integrating changes, Jonathan runs `python3 tests/assemble.py` from the root to refresh it and both Code::Blocks projects. Review generated changes before committing. If .cpp files changed names, update the VS Code task too.
5. Run the [build and test commands](docs/Reference.md#reproduce-the-tests) from the repository root. Existing test reports describe the supplied reference version. Use fresh results for the report.

[Project guide](SCFMS_Guide.pdf) · [Requirements checklist](Checklist.md) · [Example input](example/workflow.in) · [Report and evidence](docs/README.md)
