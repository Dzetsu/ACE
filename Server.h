#pragma once
#include "Equipment.h"
using namespace std;

class Server : public Equipment 
{
    int countCPU;
    string type = "Server";
public:
    Server(int id = 0, string brand = "", Date date = { 0,0,0 }, int countCPU = 0);
    void display() const override;
    void input() override;
    void save(ofstream& file) const override;
};