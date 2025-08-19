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
void sortData() {
    vector<pair<int, string>> records(db.begin(), db.end());
    std::sort(records.begin(), records.end(), [&](auto &a, auto &b) {
        stringstream ssA(a.second), ssB(b.second);
        string dateA, qtyA, priceA, itemA;
        string dateB, qtyB, priceB, itemB;
        getline(ssA, dateA, ',');
        getline(ssA, qtyA, ',');
        getline(ssA, priceA, ',');
        getline(ssA, itemA, ',');
        getline(ssB, dateB, ',');
        getline(ssB, qtyB, ',');
        getline(ssB, priceB, ',');
        getline(ssB, itemB, ',');
        int parsedA = parseDate(dateA);
        int parsedB = parseDate(dateB);
        if (parsedA == parsedB) return a.first < b.first; 
        return parsedA < parsedB;
    });
    ofstream temp("temp.csv", ios::trunc);
    for (auto& entry : records) {
        stringstream ss(entry.second);
        string date, qty, price, item;
        getline(ss, date, ',');
        getline(ss, qty, ',');
        getline(ss, price, ',');
        getline(ss, item, ',');
        temp << date << "," << entry.first << "," << qty << "," << price << "," << item << "\n";
    }
    temp.close();
    cout << "Data sorted correctly by date and saved into temp.csv\n";
}
string getTodayDate() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", ltm);
    return string(buffer);
}

void generateReport() {
    sortData();
    ifstream temp("temp.csv");
    if (!temp.is_open()) {
        cout << "Error: Could not open temp.csv" << endl;
        return;
    }
    ofstream report("report.txt", ios::trunc);
    if (!report.is_open()) {
        cout << "Error: Could not open report.txt" << endl;
        return;
    }
    report << "Report generated date: " << getTodayDate() << "\n";
    report << "---------------------------------------------------------------------------------------------------\n";
    report << left << setw(15) << "Date"
           << setw(15) << "SaleID"
           << setw(15) << "ItemName"
           << setw(12) << "Quantity"
           << setw(12) << "Price"
           << setw(15) << "SalesAmount" << "\n";
    report << "---------------------------------------------------------------------------------------------------\n";
    string line;
    string currentDate = "";
    int subtotal = 0;
    int grandTotal = 0;
    while (getline(temp, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string date, idStr, qtyStr, priceStr, item;
        getline(ss, date, ',');
        getline(ss, idStr, ',');
        getline(ss, qtyStr, ',');
        getline(ss, priceStr, ',');
        getline(ss, item, ',');
        int id = stoi(idStr);
        int qty = stoi(qtyStr);
        int price = stoi(priceStr);
        int salesAmount = qty * price;
        if (!currentDate.empty() && date != currentDate) {
            report << "---------------------------------------------------------------------------------------------------\n";
            report << "Subtotal for " << currentDate << " is : " << subtotal << "\n\n";
            subtotal = 0;
        }
        report << left << setw(15) << date
               << setw(15) << id
               << setw(15) << item
               << setw(12) << qty
               << setw(12) << price
               << setw(15) << salesAmount << "\n";
        subtotal += salesAmount;
        grandTotal += salesAmount;
        currentDate = date;
    }
    if (!currentDate.empty()) {
        report << "---------------------------------------------------------------------------------------------------\n";
        report << "Subtotal for " << currentDate << " is : " << subtotal << "\n";
    }
    report << "---------------------------------------------------------------------------------------------------\n";
    report << "Grand Total: " << grandTotal << "\n";
    temp.close();
    cout << "Report generated in report.txt\n";
}
