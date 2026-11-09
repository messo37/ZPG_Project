#pragma once

#include <observer/Observer.h>
#include <vector>

class Subject
{
private:
    std::vector<Observer*> observers;

public:
    virtual ~Subject() {}

    void attach(Observer* observer);
    void detach(Observer* observer);
    void notifyAll();
};