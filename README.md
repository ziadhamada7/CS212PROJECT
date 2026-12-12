# Clinic Appointment Desk - CS212 Final Project (Team 11)

A console program in C++ for a small clinic front desk. The receptionist adds patients, books appointments
with doctors, puts arrived patients in a waiting queue, calls them in order, and can undo the last action.

**Project URL:** https://github.com/ziadhamada7/CS212PROJECT

All data structures are written by us (no STL containers): **Stack, Queue, Linked List and BST**.
The code is C++17 and uses only `<iostream>` and `<string>`, like the labs.

## Team

| Name | ID | Section | Part |
|------|----|---------|------|
| Ziad Hamada Abdulaziz Abdel-Aty Mohamed (Team Leader) | 200068623 | F1 | BST (patients) - `patients.h` |
| Youssef Mohamed Ramadan Mahmoud | 200069161 | F1 | Stack (undo / history) - `history.h` |
| Mohamed Rizq Fouad Rizq Khedr | 200069215 | F2 | Bubble Sort, Binary Search and testing - `sortsearch.h` |
| Ammar Nasr Abdullah Mohamed Hassan Basywny | 200075862 | F1 | Circular Queue (waiting) - `waiting.h` |
| Omar Mahmoud Fayez Sayed Mohamed | 200075874 | F1 | Menu, integration and documentation - `main.cpp` |
| Kareem Gamal Eldin Abdel Salam Mohamed Nasa | 200076986 | F1 | Linked List (doctor schedules) - `schedule.h` |

## How to build and run (Visual Studio)

1. Open `ClinicAppointmentDesk.sln`.
2. Choose `Debug` and `x64`.
3. Build > Build Solution (Ctrl+Shift+B).
4. Debug > Start Without Debugging (Ctrl+F5).

The exe is created in `out\x64\Debug\ClinicAppointmentDesk.exe`.
The project uses toolset v145 (VS 2026). With an older Visual Studio: Project > Properties > General > Platform Toolset.

## Menu

| Option | What it does | Data structure |
|--------|--------------|----------------|
| 1 - 5 | Add, search, update, delete patient, display (inorder / preorder / postorder) | BST |
| 6 - 9 | Book, cancel, search and display appointments | Linked List |
| 10 | Display schedule sorted by slot | Bubble Sort |
| 11 | Find all the appointments in a slot | Binary Search |
| 12 - 14 | Patient arrived, call next patient, display queue | Circular Queue |
| 15 - 16 | Undo last book / cancel, display history | Stack |
| 17 | Summary (count of every structure) | all |
| 0 | Exit | |

Normal day: add patient (1) -> book (6) -> patient arrives (12) -> call next (13).

## Rules

- Every number must be the whole line (spaces after it are OK). `17abc`, `17.5` or `1 2` are refused and asked again.
- Names and phone are one word. Doctor names are saved in one form (`sAmI` -> `Sami`), so `SAMI` and `Sami` are the same doctor.
- IDs are positive numbers and must be unique. Phone must be exactly 11 digits.
- Slot is from 1 to 10. A doctor cannot have two appointments in the same slot. At most 100 appointments.
- A patient can have only one appointment, and cannot be deleted while they have one.
- A patient joins the queue only if they have an appointment. Calling them finishes the visit (appointment removed).
- An appointment cannot be cancelled while the patient is waiting in the queue.
- Undo works on the last book / cancel. It first looks at the top action (peek) and checks if it is safe.
  Then the action is removed from the history (pop) in both cases: done, or refused with a message
  (for example the patient is waiting), so the next undo can work.
- When a patient is deleted or a visit is finished, their actions are removed from the history, so an ID that is used
  again later cannot be changed by an old undo.
- The history keeps the last 10 actions. When it is full, the oldest action is removed to make room.
- If the input ends (EOF) the program exits safely.

## Files

```
Source_Code/   main.cpp, patients.h, schedule.h, waiting.h, history.h, sortsearch.h (843 lines)
Tests/         9 input files, their real outputs and test_cases.md (63 cases)
Screenshots/   01-16 program screenshots, 17-21 Visual Studio, code/ the code images used in the report
               (inputs for 01-16 are in Tests/screenshot_inputs)
Report/        project report (Word)
Individual_Submissions/  txt file for each student
```

Run a test (cmd): `out\x64\Debug\ClinicAppointmentDesk.exe < Tests\test1_patients_bst_input.txt`

## Limitations

- Fixed sizes: waiting queue 5 patients, undo history 10 actions, 100 appointments.
- Names are one word only.
- Undo works only for book and cancel (not for patient changes).
- The BST is not balanced, so in the worst case (IDs added in order) search is O(n).
- Data is not saved to a file.
