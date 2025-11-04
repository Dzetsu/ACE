#include "Server.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
using namespace std;

Server::Server(int id, string brand, Date date, int countCPU)
    : Equipment(id, brand, date), countCPU(countCPU) {}

void Server::display() const {
    Equipment::display();
    cout << "Тип: Сервер, Количество процессоров: " << countCPU << endl;
}

void Server::input() {
    Equipment::input();
    cout << "Введите количество процессоров: ";
    cin >> countCPU;
}

void Server::save(ofstream& file) const
{
    if (file.is_open())
    {
        file << brand << "," << id << ","
            << productionDate.day << ","
            << productionDate.month << ","
            << productionDate.year << ","
            << type << "," << countCPU;
        file << "\n";
    }
}
