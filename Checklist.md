# SCFMS | Scope and examiner checklist

Source for the requirements below is the uploaded KIE1008 Programming II group assignment, Semester I 2026/2027. Pages 1–2 specify the program and deliverables. Page 3 awards up to five marks in each of four categories. Use this as a study checklist, separate from the assessed report.

## Compulsory program requirements

| Brief | Evidence to look for in the multi-file project | Acceptance check |
|---|---|---|
| p. 1 · Person has name, ID, email and a virtual method | Person.h and Person.cpp | Sign in as each derived type. The same call to displayMenu through Person shows three different menus. |
| p. 1 · Facility Manager, Technician and Requester | Person, Console and MaintenanceSystem | Only a manager can administer accounts and dispatch. Only the responsible requester or assigned technician can change their own records. |
| p. 1 · One linked service history per request | [HistoryList.h](B_Multi/M3_Service/HistoryList.h), [HistoryList.cpp](B_Multi/M3_Service/HistoryList.cpp), ServiceHistory and MaintenanceRequest | Read dated entries including previous status, new status, actor and repair notes in insertion order. |
| pp. 1–2 · Explicit pointer-based FIFO and linked list | [HistoryList](B_Multi/M3_Service/HistoryList.cpp) and [PendingQueue](B_Multi/M4_Dispatch/PendingQueue.cpp) | Inspect new, next, head, tail and delete. Cancel a middle request and dispatch the two survivors in original order. |
| p. 1 · Role menus for submission, viewing, updating and cancellation | Console and MaintenanceSystem | Edit a pending description, then cancel with a reason. Verify retained history. |
| p. 1 · Register and remove both types of user | Manager menu | Try both unused and referenced accounts. |
| p. 1 · Assign the next pending request to a technician | [assignNext](B_Multi/M4_Dispatch/Dispatch.cpp) and PendingQueue | Dispatch without typing a request ID. No later request may jump ahead. |
| p. 1 · Pending, In Progress, Completed and service notes | MaintenanceRequest and technician menu | Assign, enter a progress note, finish with a repair note and inspect history. |
| p. 1 · Search by request ID, location or problem category | search | Use an exact ID, then mixed-case partial text. Check access scope. |
| p. 1 · Active/completed lists, target dates and overdue jobs | list, setTarget and overdue | Include both pending and assigned work in active. Exclude closed work and today's deadline from overdue. |
| pp. 1–2 · Persist users, requests, assignments, queue and history | Persistence.cpp | Restart between events. Compare user IDs, request fields, order, dates, technician IDs, statuses and notes. |
| p. 2 · Duplicate requests and nonexistent requesters | submit and login | Reject duplicate IDs and refuse a submission without an authenticated requester. |
| p. 2 · Completed assignment, empty dispatch, invalid IDs | assignNext, queue and load checks | Prevent closed jobs from entering dispatch. Reject an empty queue and an unknown or wrong-role technician. |
| p. 2 · Unauthorized actions and invalid transitions | Service-layer guards and load validation | Test cross-account changes and repeat completion. A pending job has no assigned technician. |
| p. 2 · Organized and commented C++ source | A_Single or B_Multi | Compile exactly one version. Review the manual structures and ownership comments. |

## Remaining assessed work

- The group has five members, which meets the official limit.
- Explain class design, inheritance, polymorphism, linked list and queue, testing, challenges, solutions and each person's real contribution in the group's own report.
- Demonstrate all three perspectives, FIFO, status changes, history and errors. Use captions or voice-over, put the video on an online video-sharing platform and include the link in the report.
- Submit the source and report through Spectrum by **Sunday 10 January 2027 at 11:59 pm** (last day of Week 13). Verify the link works for the examiner.

The coding request adds C++17, two equivalent formats, authentication, detailed validation, recovery and beginner instructions. The brief does not prescribe a password scheme, deadline policy, file layout or a separate Cancelled state.
