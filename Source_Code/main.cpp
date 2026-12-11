// CS212 Project - Team 11 - Clinic Appointment Desk
#include <iostream>
#include <string>
using namespace std;

#include "patients.h"
#include "schedule.h"
#include "waiting.h"
#include "history.h"
#include "sortsearch.h"

bool lineIsEmpty() {
    while (cin.peek() == ' ' || cin.peek() == '\t')
        cin.get();
    return cin.peek() == '\n' || cin.eof();
}

// the whole line must be one number (spaces after it are OK)
int readNumber() {
    int x;
    while (true) {
        cin >> x;
        if (cin.fail() && cin.eof())
            return 0;
        if (!cin.fail() && lineIsEmpty())
            return x;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input, enter a number: ";
    }
}

bool readWord(string& s) {
    cin >> s;
    if (lineIsEmpty())
        return true;
    cin.ignore(1000, '\n');
    cout << "Please enter one word only" << endl;
    return false;
}

string fixName(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (i == 0 && s[i] >= 'a' && s[i] <= 'z')
            s[i] -= 32;
        else if (i > 0 && s[i] >= 'A' && s[i] <= 'Z')
            s[i] += 32;
    }
    return s;
}

bool validPhone(string phone) {
    if (phone.length() != 11)
        return false;
    for (int i = 0; i < 11; i++) {
        if (phone[i] < '0' || phone[i] > '9')
            return false;
    }
    return true;
}

void addPatient() {
    int id;
    string name, phone;
    cout << "Enter patient ID: ";
    id = readNumber();
    if (id <= 0) {
        cout << "ID must be positive" << endl;
        return;
    }
    if (searchPatient(root, id) != nullptr) {
        cout << "This ID already exists" << endl;
        return;
    }
    cout << "Enter name: ";
    if (!readWord(name))
        return;
    cout << "Enter phone: ";
    if (!readWord(phone))
        return;
    if (!validPhone(phone)) {
        cout << "Phone must be 11 digits" << endl;
        return;
    }
    root = insertPatient(root, id, name, phone);
    patientCount++;
    cout << "Patient added" << endl;
}

void findPatient() {
    cout << "Enter patient ID: ";
    int id = readNumber();
    Node* p = searchPatient(root, id);
    if (p == nullptr) {
        cout << "Patient not found" << endl;
        return;
    }
    printPatient(p);
    Appt* a = searchByPatient(id);
    if (a != nullptr)
        printAppt(a);
}

void updatePatient() {
    cout << "Enter patient ID: ";
    int id = readNumber();
    Node* p = searchPatient(root, id);
    if (p == nullptr) {
        cout << "Patient not found" << endl;
        return;
    }
    string name, phone;
    cout << "Enter new name: ";
    if (!readWord(name))
        return;
    cout << "Enter new phone: ";
    if (!readWord(phone))
        return;
    if (!validPhone(phone)) {
        cout << "Phone must be 11 digits" << endl;
        return;
    }
    p->name = name;
    p->phone = phone;
    cout << "Patient updated" << endl;
}

void removePatient() {
    cout << "Enter patient ID: ";
    int id = readNumber();
    if (searchPatient(root, id) == nullptr) {
        cout << "Patient not found" << endl;
        return;
    }
    if (searchByPatient(id) != nullptr) {
        cout << "Patient has an appointment, cancel it first" << endl;
        return;
    }
    root = deletePatient(root, id);
    patientCount--;
    removeFromHistory(id);
    cout << "Patient deleted" << endl;
}

void displayPatients() {
    if (root == nullptr) {
        cout << "No patients" << endl;
        return;
    }
    cout << "Inorder:" << endl;
    inorder(root);
    cout << "Preorder:" << endl;
    preorder(root);
    cout << "Postorder:" << endl;
    postorder(root);
    cout << "Total patients: " << patientCount << endl;
}

void bookAppointment() {
    if (apptCount == maxAppts) {
        cout << "Schedule is full (" << maxAppts << " appointments)" << endl;
        return;
    }
    int id, pid, slot;
    string doctor;
    cout << "Enter appointment ID: ";
    id = readNumber();
    if (id <= 0 || searchAppt(id) != nullptr) {
        cout << "Wrong or used appointment ID" << endl;
        return;
    }
    cout << "Enter patient ID: ";
    pid = readNumber();
    if (searchPatient(root, pid) == nullptr) {
        cout << "Patient not found" << endl;
        return;
    }
    if (searchByPatient(pid) != nullptr) {
        cout << "Patient already has an appointment" << endl;
        return;
    }
    cout << "Enter doctor name: ";
    if (!readWord(doctor))
        return;
    doctor = fixName(doctor);
    cout << "Enter slot (1-10): ";
    slot = readNumber();
    if (slot < 1 || slot > 10) {
        cout << "Slot must be from 1 to 10" << endl;
        return;
    }
    if (slotTaken(doctor, slot)) {
        cout << "This slot is taken" << endl;
        return;
    }
    insertAppt(id, pid, doctor, slot);
    Action a = { 1, id, pid, doctor, slot };
    if (isStackFull())
        removeOldest();
    push(a);
    cout << "Appointment booked" << endl;
}

void cancelAppointment() {
    cout << "Enter appointment ID: ";
    int id = readNumber();
    Appt* ap = searchAppt(id);
    if (ap == nullptr) {
        cout << "Appointment not found" << endl;
        return;
    }
    if (inQueue(ap->patientId)) {
        cout << "Patient is waiting in the queue, cannot cancel" << endl;
        return;
    }
    Action a = { 2, ap->id, ap->patientId, ap->doctor, ap->slot };
    if (isStackFull())
        removeOldest();
    push(a);
    deleteAppt(id);
    cout << "Appointment cancelled" << endl;
}

void findAppointment() {
    cout << "Enter appointment ID: ";
    int id = readNumber();
    Appt* a = searchAppt(id);
    if (a == nullptr)
        cout << "Appointment not found" << endl;
    else
        printAppt(a);
}

void patientArrived() {
    cout << "Enter patient ID: ";
    int pid = readNumber();
    if (searchByPatient(pid) == nullptr) {
        cout << "This patient has no appointment" << endl;
        return;
    }
    if (inQueue(pid)) {
        cout << "Patient is already waiting" << endl;
        return;
    }
    if (isQueueFull()) {
        cout << "Queue is Full" << endl;
        return;
    }
    enqueue(pid);
    cout << "Patient added to the queue" << endl;
}

void callNext() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty" << endl;
        return;
    }
    int pid = dequeue();
    Appt* a = searchByPatient(pid);
    cout << "Now with the doctor:" << endl;
    printPatient(searchPatient(root, pid));
    printAppt(a);
    deleteAppt(a->id);
    removeFromHistory(pid);
}

void undo() {
    if (isStackEmpty()) {
        cout << "Nothing to undo" << endl;
        return;
    }
    // check the top action with peek, then pop it (done or refused)
    Action a = peekStack();
    bool done = false;
    if (a.type == 1) {
        Appt* ap = searchAppt(a.apptId);
        if (ap == nullptr || ap->patientId != a.patientId)
            cout << "Cannot undo, this booking is not in the schedule now" << endl;
        else if (inQueue(a.patientId))
            cout << "Cannot undo, patient is in the queue" << endl;
        else {
            deleteAppt(a.apptId);
            cout << "Booking " << a.apptId << " removed" << endl;
            done = true;
        }
    }
    else {
        if (apptCount == maxAppts)
            cout << "Cannot undo, the schedule is full" << endl;
        else if (searchPatient(root, a.patientId) == nullptr || searchByPatient(a.patientId) != nullptr
            || searchAppt(a.apptId) != nullptr || slotTaken(a.doctor, a.slot))
            cout << "Cannot undo, the slot or the patient is used now" << endl;
        else {
            insertAppt(a.apptId, a.patientId, a.doctor, a.slot);
            cout << "Appointment " << a.apptId << " is back" << endl;
            done = true;
        }
    }
    pop();
    if (!done)
        cout << "This action is removed from the history" << endl;
}

void summary() {
    cout << "Patients: " << patientCount << endl;
    cout << "Appointments: " << apptCount << endl;
    cout << "Waiting: " << queueSize() << endl;
    cout << "Actions in history: " << stackSize() << endl;
    if (!isQueueEmpty())
        cout << "Next patient: " << peek() << endl;
}

int main() {
    int choice;
    do {
        cout << "\n===== Clinic Appointment Desk =====\n";
        cout << "Patients : 1-Add  2-Search  3-Update  4-Delete  5-Display\n";
        cout << "Schedule : 6-Book  7-Cancel  8-Search  9-Display\n";
        cout << "           10-Sort by slot  11-Search by slot\n";
        cout << "Queue    : 12-Patient arrived  13-Call next  14-Display\n";
        cout << "History  : 15-Undo  16-Display\n";
        cout << "17-Summary  0-Exit\n";
        cout << "Enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1: addPatient(); break;
        case 2: findPatient(); break;
        case 3: updatePatient(); break;
        case 4: removePatient(); break;
        case 5: displayPatients(); break;
        case 6: bookAppointment(); break;
        case 7: cancelAppointment(); break;
        case 8: findAppointment(); break;
        case 9: displaySchedule(); break;
        case 10: displaySorted(); break;
        case 11:
            cout << "Enter slot: ";
            searchBySlot(readNumber());
            break;
        case 12: patientArrived(); break;
        case 13: callNext(); break;
        case 14: displayQueue(); break;
        case 15: undo(); break;
        case 16: displayStack(); break;
        case 17: summary(); break;
        case 0:
            deleteTree(root);
            root = nullptr;
            deleteSchedule();
            cout << "Goodbye" << endl;
            break;
        default: cout << "Invalid Choice" << endl;
        }
    } while (choice != 0);

    return 0;
}
