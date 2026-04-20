#include "simple.h"
#include<iostream>

namespace Station
{
    SimpleStation::SimpleStation(const std::string& new_name) : name(new_name) {}

    std::string SimpleStation::getName() const
    {
        return name;
    }

    void SimpleStation::setName(const std::string new_name)
    {
        if (new_name.empty()) throw std::invalid_argument("Empty name!");

        name = new_name;

    }

    void SimpleStation::printInfo(std::ostream& out)
    {
        out << "Name of station: " << name << std::flush;
        out << "     Type: " << this->getType() << std::endl;
    }

    StationType SimpleStation::getType() const
    {
        return SIMPLE;
    }

    bool SimpleStation::operator<(const SimpleStation& other) const 
    {
        return name < other.name;
    }
}
