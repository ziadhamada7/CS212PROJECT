# Test Cases - Clinic Appointment Desk (Team 11)

Run a test from the project folder (cmd):

```
out\x64\Debug\ClinicAppointmentDesk.exe < Tests\test1_patients_bst_input.txt
```

The real output of each run is saved in the matching `_output.txt` file.
The "Actual result" column is taken from these saved outputs.
**Normal** = normal use, **Edge** = empty / full / duplicate / missing / wrong input.

| # | Test | Type | Input (menu option) | Expected result | Actual result | Pass/Fail |
|---|------|------|---------------------|-----------------|---------------|-----------|
| 1 | Display patients when BST is empty | Edge | 5 | "No patients" | "No patients" | Pass |
| 2 | Add patients 50,30,70,20,40,60,99 | Normal | 1 | All 7 added | "Patient added" 7 times | Pass |
| 3 | Wrong phone (4 digits) | Edge | 1 -> 0101 | "Phone must be 11 digits" | "Phone must be 11 digits" | Pass |
| 4 | Duplicate patient ID | Edge | 1 -> 30 | "This ID already exists" | "This ID already exists" | Pass |
| 5 | Letters / negative ID | Edge | 1 -> abc, -5 | "Invalid input", then "ID must be positive" | "Invalid input, enter a number", "ID must be positive" | Pass |
| 6 | Inorder / Preorder / Postorder | Normal | 5 | Inorder sorted 20..99, pre starts with 50, post ends with 50 | Inorder 20,30,40,50,60,70,99; Preorder starts 50; Postorder ends 50 | Pass |
| 7 | Search patient found / not found | Normal / Edge | 2 -> 40, 2 -> 500 | Patient shown / "Patient not found" | ID 40 shown / "Patient not found" | Pass |
| 8 | Update patient (key unchanged) | Normal | 3 -> 30 | Name and phone changed | "Patient updated" | Pass |
| 9 | Delete leaf, node with 2 children, root | Edge | 4 -> 20, 70, 50 | Inorder still sorted: 30,40,60,99 | "Patient deleted" 3 times, inorder 30,40,60,99 | Pass |
| 10 | Delete missing patient | Edge | 4 -> 500 | "Patient not found" | "Patient not found" | Pass |
| 11 | Display schedule when list is empty | Edge | 9 | "Schedule is empty" | "Schedule is empty" | Pass |
| 12 | Book appointment | Normal | 6 -> 10, patient 1, Hassan, slot 3 | "Appointment booked" | "Appointment booked" | Pass |
| 13 | Duplicate appointment ID | Edge | 6 -> 10 | Refused | "Wrong or used appointment ID" | Pass |
| 14 | Book for missing patient | Edge | 6 -> patient 9 | "Patient not found" | "Patient not found" | Pass |
| 15 | Second appointment for same patient | Edge | 6 -> patient 1 | Refused | "Patient already has an appointment" | Pass |
| 16 | Doctor busy in the same slot | Edge | 6 -> Hassan slot 3 | "This slot is taken" | "This slot is taken" | Pass |
| 17 | Slot out of range | Edge | 6 -> slot 15 | "Slot must be from 1 to 10" | "Slot must be from 1 to 10" | Pass |
| 18 | Bubble Sort by slot | Normal | 10 | Slot 1 first, then slot 3 | "Schedule sorted by slot", slot 1 first | Pass |
| 19 | Binary Search by slot found / not found | Normal / Edge | 11 -> 3, 11 -> 7 | Appointment in slot 3 / "No appointment" | Slot 3 shown / "No appointment in slot 7" | Pass |
| 20 | Search appointment found / not found | Normal / Edge | 8 -> 10, 8 -> 99 | Shown / "Appointment not found" | Appt 10 shown / "Appointment not found" | Pass |
| 21 | Delete patient who has appointment | Edge | 4 -> 1 | Refused | "Patient has an appointment, cancel it first" | Pass |
| 22 | Cancel appointment, then cancel again | Normal / Edge | 7 -> 11 twice | Cancelled / "not found" | "Appointment cancelled" / "Appointment not found" | Pass |
| 23 | Call next when queue is empty | Edge | 13 | "Queue is Empty" | "Queue is Empty" | Pass |
| 24 | Arrive without appointment | Edge | 12 -> 7 | Refused | "This patient has no appointment" | Pass |
| 25 | Same patient arrives twice | Edge | 12 -> 1 twice | "already waiting" | "Patient is already waiting" | Pass |
| 26 | Queue full (5 chairs) | Edge | 12 -> 6th patient | "Queue is Full" | "Queue is Full" | Pass |
| 27 | Cancel while patient is waiting | Edge | 7 -> 1 | Refused | "Patient is waiting in the queue, cannot cancel" | Pass |
| 28 | FIFO order + circular wraparound | Normal | 13, 13, 12 -> 6, 14 | 1 then 2 called; queue 3 4 5 6 | Patient 1 then 2 called; "Front -> 3 4 5 6 <- Rear" | Pass |
| 29 | Undo / history when stack is empty | Edge | 15, 16 | "Nothing to undo" / "History is empty" | "Nothing to undo" / "History is empty" | Pass |
| 30 | Undo cancel (LIFO) | Normal | 7 -> 1, 15 | Appointment 1 is back | "Appointment 1 is back" | Pass |
| 31 | Undo booking | Normal | 15 | Booking removed from list | "Booking 2 removed" | Pass |
| 32 | Undo refused: patient in queue | Edge | 12 -> 2, 15 | Refused, action removed from history | "Cannot undo, patient is in the queue" + "This action is removed from the history" | Pass |
| 33 | Undo after the visit is finished | Edge | 13, 15 | Visit actions were cleaned, nothing to undo | "Nothing to undo" | Pass |
| 34 | History stack full (10) | Edge | 6 eleven times | 11th booking works, oldest action removed, history 10/10 | "History is full, the oldest action is removed", "Actions: 10 of 10" | Pass |
| 35 | Invalid menu choice / letters | Edge | 99, x | "Invalid Choice" / "Invalid input" | "Invalid Choice" / "Invalid input, enter a number" | Pass |
| 36 | Full workflow: add -> book -> arrive -> call -> delete | Normal | test6 | All steps work together | All steps done, "Patient deleted" | Pass |
| 37 | Summary counts | Normal | 17 | Counts of all 4 structures | Patients / Appointments / Waiting / Actions in history shown | Pass |
| 38 | Exit | Normal | 0 | "Goodbye" | "Goodbye" | Pass |
| 39 | Number with letters after it | Edge | menu -> 17abc | Whole line refused, nothing runs | "Invalid input, enter a number", summary runs only after 17 | Pass |
| 40 | Decimal / two numbers / spaces after number | Edge | 17.5, 1 2, "17   " | 17.5 and 1 2 refused, 17 with spaces accepted | 17.5 and 1 2: "Invalid input"; "17   ": summary shown | Pass |
| 41 | Integer overflow | Edge | 99999999999 | Refused, asks again | "Invalid input, enter a number" | Pass |
| 42 | ID with letters | Edge | 1 -> 5x | Refused, asks again | "Invalid input, enter a number", then name asked | Pass |
| 43 | Name with two words | Edge | 1 -> "Ali Hassan" | Refused, next input not affected | "Please enter one word only", next menu input works ("No patients") | Pass |
| 44 | Phone with a space | Edge | 1 -> "0101 2345678" | Refused | "Please enter one word only" | Pass |
| 45 | Update with two-word name | Edge | 3 -> "Ali Samy" | Refused, data not changed | "Please enter one word only", patient still "Ali" | Pass |
| 46 | Doctor name with two words | Edge | 6 -> "Dr Sami" | Refused | "Please enter one word only" | Pass |
| 47 | Slot 3.5 | Edge | 6 -> slot 3.5 | Refused, asks again | "Invalid input", then booked in slot 3 | Pass |
| 48 | Same doctor in other letter case | Edge | 6 -> SAMI slot 3 | "This slot is taken" | "This slot is taken" | Pass |
| 49 | Doctor name saved in one form | Normal | 6 -> sAmI slot 4 | Saved as "Sami" | "Dr. Sami  Slot: 4" | Pass |
| 50 | Search slot with two appointments | Normal | 11 -> 3 | Both appointments shown | Appt 1 (Sami) and Appt 3 (Hassan) shown | Pass |
| 51 | Input ends without 0 (EOF) | Edge | file ends with 17abc | Program exits safely | "Goodbye" | Pass |
| 52 | Patient ID reuse after cancel (Ali -> Omar) | Edge | test8 part A | Undo does not give Ali's appointment to Omar | "History is empty" after delete, "Nothing to undo", "Schedule is empty" | Pass |
| 53 | Patient ID reuse after visit | Edge | test8 part B | No old action for the new patient | "History is empty", "Nothing to undo" | Pass |
| 54 | Appointment ID reuse after cancel | Edge | test8 part C | Old actions cannot remove the new booking 5 | "Cannot undo, this booking is not in the schedule now", appt 5 of patient 3 still there | Pass |
| 55 | Appointment ID reuse after visit | Edge | test8 part D | Undo removes only the new booking 6 | "Booking 6 removed", then "Nothing to undo" | Pass |
| 56 | History cleanup: several actions | Edge | delete patient 2 | 2 actions removed, order kept | "Actions: 2 of 10" (appt 12, then appt 11) | Pass |
| 57 | History cleanup: one action | Edge | visit of patient 4 | 1 action removed | "Actions: 1 of 10" | Pass |
| 58 | History cleanup: all actions | Edge | visit of patient 3 | History empty | "History is empty", "Actions in history: 0" | Pass |
| 59 | 100 appointments | Normal | 6 x 100 | All booked | "Appointment booked" x 100, "Appointments: 100" | Pass |
| 60 | 101st appointment | Edge | 6 | Refused before asking anything | "Schedule is full (100 appointments)" | Pass |
| 61 | Stack full during 100 bookings | Edge | 6 x 100 | No booking lost, history keeps last 10 | "Actions: 10 of 10" (appt 100 .. 91) | Pass |
| 62 | Queue full makes no change | Edge | 12 -> 6th patient | Refused, queue still 5 | "Queue is Full", "Waiting: 5 of 5" | Pass |
| 63 | Search slot with 10 appointments | Normal | 11 -> 3 | All 10 shown | 10 appointments (Adel .. Jamal) | Pass |

Test files: test1 = 1-10, test2 = 11-22, test3 = 23-28, test4 = 29-33, test5 = 34-34, test6 = 35-38, test7 = 39-51, test8 = 52-58, test9 = 59-63.

Not testable from the menu: `pop()` / `peekStack()` on an empty stack (undo checks `isStackEmpty()` first, so the
underflow message is only a safety check), and undo of a cancel when the schedule has 100 appointments (any action
after the cancel is above it in the stack, so the schedule has fewer than 100 when the cancel is on top).
