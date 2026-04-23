#ifndef IVEHICLE_H
#define IVEHICLE_H

#include <iostream>
#include <string>
using namespace std;

class IVehicle {
public:
    virtual void displayDetails() const = 0;
    virtual double getPrice() const = 0;
    virtual string getType() const = 0;
    virtual bool sameCompany(string name) const = 0;
    virtual ~IVehicle() {}
};

#endif