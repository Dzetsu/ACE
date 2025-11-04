#pragma once
#include "Equipment.h"
using namespace std;

class Laptop : public Equipment 
{
    double weight;
    string type = "Laptop";

public:
    Laptop(int id = 0, string brand = "", Date date = { 0,0,0 }, double weight = 0.0);
    void display() const override;
    void input() override;
    void save(ofstream& file) const override;
};