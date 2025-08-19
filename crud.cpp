#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include "crud.h"

using namespace std;

string filename = "data.csv";
unordered_map<int, string> db; 

void searchID(){
 int id;
    cout << "Enter ID to update: ";
    cin >> id;
    if (db.find(id) == db.end()) {
        cout << "Record not found.\n";
        return;
    }
}
void loadData() {
    db.clear();
    ifstream file(filename);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string date, idStr, qty, price;
        getline(ss, date, ',');
        getline(ss, idStr, ',');
        getline(ss, qty, ',');
        getline(ss, price, ',');
        int id = stoi(idStr);
        db[id] = date + "," + qty + "," + price;
    }
    file.close();
}


void saveData() {
    ofstream file(filename, ios::trunc);
    for (auto& entry : db) {
        file << entry.second.substr(0, entry.second.find(',')) << "," // date
             << entry.first << "," 
             << entry.second.substr(entry.second.find(',') + 1) << "\n"; // qty, price
    }
    file.close();
}

int getLastID() {
    int lastID = 0;
    for (auto& entry : db) {
        if (entry.first > lastID) lastID = entry.first;
    }
    return lastID;
}

void view() {
    cout << "\nAvailable data:\n";
    for (auto& entry : db) {
        cout << entry.second.substr(0, entry.second.find(',')) << "," 
             << entry.first << "," 
             << entry.second.substr(entry.second.find(',') + 1) << "\n";
    }
}

void create(int& currentID) {
    string dates;
    int quantity, price;

    cout << "Enter unit price date: ";
    cin >> dates;
    cout << "Enter item quantity: ";
    cin >> quantity;
    cout << "Enter unit price: ";
    cin >> price;

    currentID++;
    db[currentID] = dates + "," + to_string(quantity) + "," + to_string(price);
    cout << "Record saved with ID: " << currentID << endl;
    saveData();
}



void remove() {
    int id;
    cout << "Enter ID to delete: ";
    cin >> id;
    if (db.erase(id)) {
        cout << "Record deleted.\n";
        saveData();
    } else {
        cout << "Record not found.\n";
    }
}

void crud() {
    loadData();
    int choice;
    int currentID = getLastID();

    while (true) {
        cout << "\nEnter your choice\n1.Create\n2.Read\n3.Update\n4.Delete\n5.Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            create(currentID);
        } else if (choice == 2) {
            view();
        } else if (choice == 3) {
            update();
        } else if (choice == 4) {
            remove();
        } else if (choice == 5) {
            cout << "Exiting...\n";
            break;
        } else {
            cout << "Invalid choice, try again.\n";
        }
    }
}
