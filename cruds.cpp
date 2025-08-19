#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>       
#include <algorithm>    
#include <utility>     
#include<iomanip>
#include "crud.h"

using namespace std;
string filename = "data.csv";
unordered_map<int, std::string> db;

void loadData() {
    db.clear();
    ifstream file(filename);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string date, idStr, qty, price, item;
        getline(ss, date, ',');
        getline(ss, idStr, ',');
        getline(ss, qty, ',');
        getline(ss, price, ',');
        getline(ss, item, ','); 
        int id = stoi(idStr);
        db[id] = date + "," + qty + "," + price + "," + item;
    }
    file.close();
}

void saveData() {
    ofstream file(filename, ios::trunc);
    for (auto& entry : db) {
        stringstream ss(entry.second);
        string date, qty, price, item;
        getline(ss, date, ',');
        getline(ss, qty, ',');
        getline(ss, price, ',');
        getline(ss, item, ',');
        file << date << "," << entry.first << "," << qty << "," << price << "," << item << "\n";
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
        stringstream ss(entry.second);
        string date, qty, price, item;
        getline(ss, date, ',');
        getline(ss, qty, ',');
        getline(ss, price, ',');
        getline(ss, item, ',');
        cout << date << "\t" << entry.first << "\t" << qty << "\t" << price << "\t" << item << "\n";
    }
}

void create(int& currentID) {
    view();
    string date, item;
    int quantity, price;
    cout << "Enter unit price date: ";
    cin >> date;
    cout << "Enter item quantity: ";
    cin >> quantity;
    cout << "Enter unit price: ";
    cin >> price;
    cout << "Enter item: ";
    cin >> item;
    currentID++;
    db[currentID] = date + "," + to_string(quantity) + "," + to_string(price) + "," + item;
    cout << "Record saved with ID: " << currentID << endl;
    saveData();
}

void update() {
    int id;
    cout << "Enter ID to update: ";
    cin >> id;
    if (db.find(id) == db.end()) {
        cout << "Record not found.\n";
        return;
    }
    string data = db[id];
    stringstream ss(data);
    string date, qtyStr, priceStr, itemStr;
    getline(ss, date, ',');
    getline(ss, qtyStr, ',');
    getline(ss, priceStr, ',');
    getline(ss, itemStr, ',');
    string choice;
    cout << "Which field do you want to update? (date / quantity / price / item): ";
    cin >> choice;
    if (choice == "date") {
        cout << "Enter new date: ";
        cin >> date;
    } 
    else if (choice == "quantity") {
        int newQty;
        cout << "Enter new quantity: ";
        cin >> newQty;
        qtyStr = to_string(newQty);
    } 
    else if (choice == "price") {
        int newPrice;
        cout << "Enter new price: ";
        cin >> newPrice;
        priceStr = to_string(newPrice);
    } 
    else if (choice == "item") {
        cout << "Enter new item: ";
        cin >> itemStr;
    }
    else {
        cout << "Invalid field.\n";
        return;
    }
    db[id] = date + "," + qtyStr + "," + priceStr + "," + itemStr;
    cout << "Record updated successfully.\n";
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
        cout << "\nEnter your choice\n1.Create\n2.Read\n3.Update\n4.Delete\n5.Report\nChoice: ";
        cin >> choice;
        if (choice == 1) create(currentID);
         else if (choice == 2)  view();
         else if (choice == 3)  update();
        else if (choice == 4)  remove();
         else if (choice == 5) generateReport();
         else if (choice == 6)  break;
        else  cout << "Invalid choice, try again.\n";
    }
}
int parseDate(const string &date) {
    int d, m, y;
    char sep;
    stringstream ss(date);
    ss >> d >> sep >> m >> sep >> y;
    return y * 10000 + m * 100 + d;
}
