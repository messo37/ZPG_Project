#include <observer/Subject.h>

void Subject::attach(Observer* observer)
{
    for (Observer* o : observers)
    {
        if (o == observer)
        {
            return;
        }
    }
    observers.push_back(observer);
}

void Subject::detach(Observer* observer)
{
    for (int i = 0; i < (int)observers.size(); i++)
    {
        if (observers[i] == observer)
        {
            observers.erase(observers.begin() + i);
            return;
        }
    }
}

void Subject::notifyAll()
{
    for (Observer* observer : observers)
    {
        observer->notify(this);
    }
}