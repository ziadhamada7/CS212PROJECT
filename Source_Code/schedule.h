// Linked list of appointments (doctor schedules)
#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Appt {
    int id = 0;
    int patientId = 0;
    string doctor;
    int slot = 0;
    Appt* next = nullptr;
};

Appt* head = nullptr;
int apptCount = 0;
int maxAppts = 100;

void insertAppt(int id, int patientId, string doctor, int slot) {
    Appt* newNode = new Appt;
    newNode->id = id;
    newNode->patientId = patientId;
    newNode->doctor = doctor;
    newNode->slot = slot;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
    }
    else {
        Appt* temp = head;
        while (temp->next != nullptr)
            temp = temp->next;
        temp->next = newNode;
    }
    apptCount++;
}

Appt* searchAppt(int id) {
    Appt* temp = head;
    while (temp != nullptr) {
        if (temp->id == id)
            return temp;
        temp = temp->next;
    }
    return nullptr;
}

Appt* searchByPatient(int patientId) {
    Appt* temp = head;
    while (temp != nullptr) {
        if (temp->patientId == patientId)
            return temp;
        temp = temp->next;
    }
    return nullptr;
}

bool slotTaken(string doctor, int slot) {
    Appt* temp = head;
    while (temp != nullptr) {
        if (temp->doctor == doctor && temp->slot == slot)
            return true;
        temp = temp->next;
    }
    return false;
}

bool deleteAppt(int id) {
    if (head == nullptr)
        return false;

    if (head->id == id) {
        Appt* temp = head;
        head = head->next;
        delete temp;
        apptCount--;
        return true;
    }

    Appt* prev = head;
    Appt* curr = head->next;
    while (curr != nullptr) {
        if (curr->id == id) {
            prev->next = curr->next;
            delete curr;
            apptCount--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void printAppt(Appt* a) {
    cout << "  Appt: " << a->id << "  Patient: " << a->patientId
         << "  Dr. " << a->doctor << "  Slot: " << a->slot << endl;
}

void displaySchedule() {
    if (head == nullptr) {
        cout << "Schedule is empty" << endl;
        return;
    }
    Appt* temp = head;
    while (temp != nullptr) {
        printAppt(temp);
        temp = temp->next;
    }
    cout << "Total appointments: " << apptCount << endl;
}

void deleteSchedule() {
    while (head != nullptr) {
        Appt* temp = head;
        head = head->next;
        delete temp;
    }
    apptCount = 0;
}
