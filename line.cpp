#include "line.h"
#include<iostream>

namespace MetroApp
{
	MetroLine::MetroLine(const std::string& new_name) : name(new_name) {}

    std::string MetroLine::getName() const 
    {
        return name;
    }

    Table<SimpleStation> MetroLine::getTableCopy()
    {
        return table_of_stations;
    }

    Table<SimpleStation>& MetroLine::getTableOfStations() 
    {
        return table_of_stations;
    }

    const Table<SimpleStation>& MetroLine::getTableOfStations() const
    {
        return table_of_stations;
    }

    void MetroLine::setName(const std::string& line_name)
    {
        name = line_name;
    }

    void MetroLine::addStation(SimpleStation* station) 
    {
        table_of_stations.addElement(station);
    }

    void MetroLine::viewStations(std::ostream& out) {
        auto iterator = table_of_stations.begin();
        SimpleStation* station;
        while ((station = iterator.moveToNext()) != nullptr)
        {
            station->printInfo(out);
        }
    }
}