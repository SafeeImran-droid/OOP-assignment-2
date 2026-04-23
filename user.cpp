#ifndef IUSER_H
#define IUSER_H

#include <iostream>
#include <string>
using namespace std;

class IUser {
public:
    virtual void displayDetails() const = 0;
    virtual string getRole() const = 0;
    virtual int getId() const = 0;
    virtual ~IUser() {}
};

#endif