#ifndef ILISTABLE_H
#define ILISTABLE_H

#include <iostream>
#include <string>
using namespace std;

class IListable {
public:
    virtual void approve() = 0;
    virtual void remove() = 0;
    virtual bool isActive() const = 0;
    virtual void show() const = 0;
    virtual ~IListable() {}
};

#endif