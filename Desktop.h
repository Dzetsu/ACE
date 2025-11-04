#pragma once
#include "Equipment.h"
using namespace std;

class Desktop : public Equipment {
    string formFactor;
    string type = "Desktop";
public:
    Desktop(int id = 0, string brand = "", Date date = { 0,0,0 }, string formFactor = "");
    void display() const override;
    void input() override;
    void save(ofstream& file) const override;
};
