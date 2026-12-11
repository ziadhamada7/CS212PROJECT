// Stack of last actions for undo (LIFO)
#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Action {
    int type = 0;   // 1 = book, 2 = cancel
    int apptId = 0;
    int patientId = 0;
    string doctor;
    int slot = 0;
};

Action stackArr[10];
int top = -1;
int sn = 10;

bool isStackEmpty() {
    return top == -1;
}

bool isStackFull() {
    return top == sn - 1;
}

int stackSize() {
    return top + 1;
}

void push(Action a) {
    if (isStackFull()) {
        cout << "Stack Overflow" << endl;
        return;
    }
    top++;
    stackArr[top] = a;
}

Action pop() {
    Action a;
    if (isStackEmpty()) {
        cout << "Stack Underflow" << endl;
        return a;
    }
    a = stackArr[top];
    top--;
    return a;
}

Action peekStack() {
    Action a;
    if (isStackEmpty()) {
        cout << "Stack is Empty" << endl;
        return a;
    }
    return stackArr[top];
}

void removeOldest() {
    for (int i = 0; i < top; i++)
        stackArr[i] = stackArr[i + 1];
    top--;
    cout << "History is full, the oldest action is removed" << endl;
}

// remove all actions of one patient, the other actions keep their order
void removeFromHistory(int patientId) {
    int k = 0;
    for (int i = 0; i <= top; i++) {
        if (stackArr[i].patientId != patientId) {
            stackArr[k] = stackArr[i];
            k++;
        }
    }
    top = k - 1;
}

void displayStack() {
    if (isStackEmpty()) {
        cout << "History is empty" << endl;
        return;
    }
    for (int i = top; i >= 0; i--) {
        if (stackArr[i].type == 1)
            cout << "  Book   ";
        else
            cout << "  Cancel ";
        cout << "appt " << stackArr[i].apptId << " (patient " << stackArr[i].patientId
             << ", Dr. " << stackArr[i].doctor << ", slot " << stackArr[i].slot << ")" << endl;
    }
    cout << "Actions: " << stackSize() << " of " << sn << endl;
}
