#ifndef ISEARCHABLE_H
#define ISEARCHABLE_H

#include <iostream>
#include <string>
using namespace std;

class ISearchable {
public:
    virtual void search(string query) const = 0;
    virtual void showAll() const = 0;
    virtual int count() const = 0;
    virtual ~ISearchable() {}
};

#endif