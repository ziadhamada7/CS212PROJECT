// BST of patients (key = patient ID)
#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Node {
    int id = 0;
    string name;
    string phone;
    Node* left = nullptr;
    Node* right = nullptr;
};

Node* root = nullptr;
int patientCount = 0;

Node* createNode(int id, string name, string phone) {
    Node* newNode = new Node;
    newNode->id = id;
    newNode->name = name;
    newNode->phone = phone;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

Node* insertPatient(Node* r, int id, string name, string phone) {
    if (r == nullptr)
        return createNode(id, name, phone);
    if (id < r->id)
        r->left = insertPatient(r->left, id, name, phone);
    else if (id > r->id)
        r->right = insertPatient(r->right, id, name, phone);
    return r;
}

Node* searchPatient(Node* r, int id) {
    if (r == nullptr || r->id == id)
        return r;
    if (id < r->id)
        return searchPatient(r->left, id);
    return searchPatient(r->right, id);
}

Node* findMin(Node* r) {
    while (r->left != nullptr)
        r = r->left;
    return r;
}

Node* deletePatient(Node* r, int id) {
    if (r == nullptr)
        return r;
    if (id < r->id)
        r->left = deletePatient(r->left, id);
    else if (id > r->id)
        r->right = deletePatient(r->right, id);
    else {
        if (r->left == nullptr) {
            Node* temp = r->right;
            delete r;
            return temp;
        }
        if (r->right == nullptr) {
            Node* temp = r->left;
            delete r;
            return temp;
        }
        // two children: copy the smallest node of the right subtree, then delete it
        Node* temp = findMin(r->right);
        r->id = temp->id;
        r->name = temp->name;
        r->phone = temp->phone;
        r->right = deletePatient(r->right, temp->id);
    }
    return r;
}

void printPatient(Node* p) {
    cout << "  ID: " << p->id << "  Name: " << p->name << "  Phone: " << p->phone << endl;
}

void inorder(Node* r) {
    if (r == nullptr)
        return;
    inorder(r->left);
    printPatient(r);
    inorder(r->right);
}

void preorder(Node* r) {
    if (r == nullptr)
        return;
    printPatient(r);
    preorder(r->left);
    preorder(r->right);
}

void postorder(Node* r) {
    if (r == nullptr)
        return;
    postorder(r->left);
    postorder(r->right);
    printPatient(r);
}

void deleteTree(Node* r) {
    if (r == nullptr)
        return;
    deleteTree(r->left);
    deleteTree(r->right);
    delete r;
}
