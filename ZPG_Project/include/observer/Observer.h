#pragma once

class Subject;

class Observer
{
public:
    virtual ~Observer() {}
    virtual void notify(Subject* subject) = 0;
};