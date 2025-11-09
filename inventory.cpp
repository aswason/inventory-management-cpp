#include <iostream>
#include <fstream>
#include <string>
using namespace std;
const int MAX_ITEMS = 100;
string itemNames[MAX_ITEMS];
int itemQty[MAX_ITEMS];
double itemPrice[MAX_ITEMS];
int itemCount = 0;


// Function declarations
void addItem();
void listItems();
void saveToFile();
void loadFromFile();
double totalValue();
int main() {
int choice;
loadFromFile();


do {
cout << "\n=== Inventory Management System ===\n";
cout << "1. Add Item\n2. List Items\n3. Total Value\n4. Save & Exit\nChoice: ";
cin >> choice;


switch(choice) {
case 1: addItem(); break;
case 2: listItems(); break;
case 3: cout << "Total Inventory Value: $" << totalValue() << endl; break;
case 4: saveToFile(); cout << "Data saved. Exiting...\n"; break;
default: cout << "Invalid option. Try again.\n"; break;
}
} while(choice != 4);
return 0;
}


void addItem() {
if (itemCount >= MAX_ITEMS) {
cout << "Inventory full!\n";
return;
}


cout << "Enter item name: ";
cin.ignore();
getline(cin, itemNames[itemCount]);


cout << "Enter quantity: ";
cin >> itemQty[itemCount];
while (itemQty[itemCount] < 0) {
cout << "Invalid. Enter positive quantity: ";
cin >> itemQty[itemCount];
}


cout << "Enter price: $";
cin >> itemPrice[itemCount];
while (itemPrice[itemCount] < 0) {
cout << "Invalid. Enter positive price: $";
cin >> itemPrice[itemCount];
}


itemCount++;
cout << "Item added successfully!\n";
}
void listItems() {
cout << "\nID Name Qty Price\n";
cout << "--------------------------------------\n";
for (int i = 0; i < itemCount; i++) {
cout << i + 1 << " " << itemNames[i] << "\t" << itemQty[i] << "\t$" << itemPrice[i] << endl;
}
}


double totalValue() {
double sum = 0;
for (int i = 0; i < itemCount; i++) {
sum += itemQty[i] * itemPrice[i];
}
return sum;
}


void saveToFile() {
ofstream file("inventory.txt");
for (int i = 0; i < itemCount; i++) {
file << itemNames[i] << "," << itemQty[i] << "," << itemPrice[i] << "\n";
}
file.close();
}


void loadFromFile() {
ifstream file("inventory.txt");
if (!file) return;


string name;
int qty;
double price;
while (getline(file, name, ',')) {
file >> qty;
file.ignore();
file >> price;
file.ignore();
itemNames[itemCount] = name;
itemQty[itemCount] = qty;
itemPrice[itemCount] = price;
itemCount++;
}
file.close();
}