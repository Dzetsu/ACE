#include <iostream>
#include <vector>
#include <fstream>
#include <stdexcept>
#include "Equipment.h"
#include "Laptop.h"
#include "Desktop.h"
#include "Server.h"

using namespace std;

vector<Equipment*> equipments; 
int nextId = 1; 


void saveToFile(const string& filename) 
{
    saveEquipment(equipments, filename);
    for (auto eq : equipments) 
    {
        eq->display();
    }
    cout << "Конец!";
}

void addEquipment() 
{
    cout << "\nВыберите тип:\n" 
        << "1. Ноутбук\n" 
        << "2. Настольный ПК\n" 
        << "3. Сервер\n\n" 
        << "Ваш выбор: ";
    int choice;
    cin >> choice;

    Equipment* eq = nullptr;

    switch (choice) 
    {
    case 1: eq = new Laptop(); break;
    case 2: eq = new Desktop(); break;
    case 3: eq = new Server(); break;
    default: cout << "Неверный выбор!" << endl; return;
    }

    eq->setId(nextId++);
    eq->input();
    equipments.push_back(eq);
    cout << "Техника успешно добавлена.\n";
}

void deleteEquipment() 
{
    cout << "Введите ID техники для удаления: ";
    int id;
    cin >> id;
    for (auto it = equipments.begin(); it != equipments.end(); ++it) 
    {
        if ((*it)->getId() == id) 
        {
            delete* it;
            equipments.erase(it);
            cout << "Техника удалена.\n";
            return;
        }
    }
    cout << "Техника с таким ID не найдена.\n";
}

void editEquipment() {
    cout << "Введите ID техники для редактирования: ";
    int id;
    cin >> id;
    for (auto eq : equipments) 
    {
        if (eq->getId() == id) 
        {
            eq->input();
            cout << "Данные техники обновлены.\n";
            return;
        }
    }
    cout << "Техника с таким ID не найдена.\n";
}

void showAll() 
{
    for (auto eq : equipments) 
    {
        eq->display();
    }
}

void showOne() 
{
    cout << "Введите ID техники для просмотра: ";
    int id;
    cin >> id;
    for (auto eq : equipments) 
    {
        if (eq->getId() == id) 
        {
            eq->display();
            return;
        }
    }
    cout << "Техника с таким ID не найдена.\n";
}

void menu() 
{
    while (true) 
    {
        cout << "\n1. Показать всю технику\n"
            << "2. Добавить технику\n"
            << "3. Удалить технику\n"
            << "4. Редактировать технику\n"
            << "5. Показать конкректную технику\n" 
            << "6. Выход\n\n" 
            << "Ваш выбор: ";
        int choice;
        cin >> choice;
        cout << "\n";
        try 
        {
            switch (choice) 
            {
            case 1: showAll(); break;
            case 2: addEquipment(); break;
            case 3: deleteEquipment(); break;
            case 4: editEquipment(); break;
            case 5: showOne(); break;
            case 6: saveToFile("equipment.txt"); return;
            default: cout << "Неверный выбор.\n";
            }
        }
        catch (exception& e) {
            cout << "Ошибка: " << e.what() << endl;
        }
    }
}

int main() 
{
    setlocale(LC_ALL, "Russian");
    cout << "Программа учёта компьютерной техники\n";
    nextId = loadEquipment(equipments, "equipment.txt");
    menu();

    return 0;
}
