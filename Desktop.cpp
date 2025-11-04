#include "Desktop.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
using namespace std;

Desktop::Desktop(int id, string brand, Date date, string formFactor)
    : Equipment(id, brand, date), formFactor(formFactor) {}

void Desktop::display() const {
    Equipment::display();
    cout << "Тип: Настольный ПК, Форм-фактор: " << formFactor << endl;
}

void Desktop::input() {
    Equipment::input();
    cout << "Введите форм-фактор (например, ATX, Mini-ITX): ";
    cin >> formFactor;
}

void Desktop::save(ofstream& file) const
{
    if (file.is_open())
    {
        file << brand << "," << id << ","
            << productionDate.day << ","
            << productionDate.month << ","
            << productionDate.year << ","
            << type << "," << formFactor;
        file << "\n";
    }
}
