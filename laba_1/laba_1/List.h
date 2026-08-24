#pragma once
#include <string>
#include "functions.h"
#include "Constants.h"
#include "Extensions.h"

using namespace std;

struct Node {
    string surname{};
    string name{};
    string lastname{};
    string age{};
    string family_status{};
    Node* pNext{};

    Node(string surname = "ND", string name = "ND", string lastname = "ND", string age = "ND", string family_status = "ND", Node* pNext = nullptr) {
        surname = this->surname;
        name = this->name;
        lastname = this->lastname;
        age = this->age;
        family_status = this->family_status;
        pNext = this->pNext;
    }
};

struct List {
    List();
    ~List();
    void List_input();
    void Add_Data(vector<string>& data);
    void Show();
    void pop_front();
    void Set_default();
    void Sort_data();
    void Search();
    void Check();
    Node* Move(int index);
    Node* first;
    Node* last;
    int Size;
};