#pragma once
#include <string>
#include <vector>
using namespace std;

struct Date 
{
    int day, month, year;
};

class Equipment 
{
protected:
    int id;
    string brand;
    Date productionDate;

public:
    Equipment(int id = 0, string brand = "", Date date = { 0,0,0 });
    virtual ~Equipment();

    virtual void display() const;
    virtual void input();
    virtual void save(ofstream& file) const;

    int getId() const; 
    string getBrand();
    Date getProdDate();

    void setId(int newId);
    void setBrand(string newBrand);
    void setProdDate(Date newProdDate);

    bool operator==(const Equipment& other) const; 
};

int loadEquipment(vector<Equipment*>& equipments, const string& filename);
void saveEquipment(const vector<Equipment*>& students, const string& filename);
