#include "Laptop.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
using namespace std;

Laptop::Laptop(int id, string brand, Date date, double weight)
    : Equipment(id, brand, date), weight(weight) {}

void Laptop::display() const {
    Equipment::display();
    cout << "Тип: Ноутбук, Вес: " << weight << " кг" << endl;
}

void Laptop::input() {
    Equipment::input();
    cout << "Введите вес (кг): ";
    cin >> weight;
}

void Laptop::save(ofstream& file) const
{
    if (file.is_open())
    {
        file << brand << "," << id << ","
            << productionDate.day << ","
            << productionDate.month << ","
            << productionDate.year << ","
            << type << "," << weight;
        file << "\n";
    }
}

