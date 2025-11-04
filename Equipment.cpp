#include "Equipment.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "Laptop.h"
#include "Desktop.h"
#include "Server.h"

using namespace std;

Equipment::Equipment(int id, string brand, Date date)
    : id(id), brand(brand), productionDate(date) {}

void Equipment::display() const 
{
    cout << "\nID: " << id << ", Бренд: " << brand
        << ", Дата выпуска: " << productionDate.day << "."
        << productionDate.month << "." << productionDate.year << endl;
}

void Equipment::input() 
{
    cout << "Введите бренд: ";
    cin >> brand;
    cout << "Введите дату выпуска (через пробел, день месяц год): ";
    cin >> productionDate.day >> productionDate.month >> productionDate.year;
}

void Equipment::save(ofstream& file) const
{
    if (file.is_open())
    {
        file << brand << "," << id << ","
            << productionDate.day << ","
            << productionDate.month << ","
            << productionDate.year;
        file << "\n";
    }
}

int Equipment::getId() const {
    return id;
}

string Equipment::getBrand()
{
    return brand;
}

Date Equipment::getProdDate()
{
    return productionDate;
}

void Equipment::setId(int newId)
{
    id = newId;
}

void Equipment::setBrand(string newBrand)
{
    brand = newBrand;
}

void Equipment::setProdDate(Date newProdDate)
{
    productionDate = newProdDate;
}

int loadEquipment(vector<Equipment*>& equipments, const string& filename)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cout << "Файл не найден, начинаем с пустого списка.\n";
        return 1;
    }

    equipments.clear();
    string line;
    int maxId = 1;
    while (getline(file, line))
    {
        stringstream ss(line);
        string brand, type;
        int id, day, month, year;

        getline(ss, brand, ',');
        ss >> id;
        ss.ignore();
        ss >> day;
        ss.ignore();
        ss >> month;
        ss.ignore();
        ss >> year;
        ss.ignore();
        getline(ss, type, ',');

        if (type == "Laptop")
        {
            double weight;
            ss >> weight;
            equipments.push_back(new Laptop(id, brand, { day, month, year }, weight));
            if (maxId < id)
            {
                maxId = id;
            }
            else if (maxId == id)
            {
                maxId++;
            }
            
        }
        else if (type == "Desktop")
        {
            string formFactor;
            getline(ss, formFactor, ',');
            equipments.push_back(new Desktop(id, brand, { day, month, year }, formFactor));
            if (maxId < id)
            {
                maxId = id;
            }
            else if (maxId == id)
            {
                maxId++;
            }
        }
        else if (type == "Server")
        {
            int countCPU;
            ss >> countCPU;
            equipments.push_back(new Server(id, brand, { day, month, year }, countCPU));
            if (maxId < id)
            {
                maxId = id;
            }
            else if (maxId == id)
            {
                maxId++;
            }
        }
        else
        {
            cout << "\n*------------------------------*" << endl;
            cout << "Файл пуст или неизвестный тип\n";
            cout << "*------------------------------*" << endl;
        }
    }
    return maxId;
}


Equipment::~Equipment() {}

bool Equipment::operator==(const Equipment& other) const 
{
    return id == other.id;
}

void saveEquipment(const vector<Equipment*>& equipments, const string& filename)
{
    ofstream file(filename);
    if (!file.is_open())
    {
        cout << "Ошибка открытия файла для записи.\n";
        return;
    }

    for (const auto eq : equipments)
    {
        eq->save(file); 
    }

    file.close();
}