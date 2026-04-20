#include "hub.h"
#include<iostream>

namespace Station
{
    Hub::Hub(const std::string& new_name) : SimpleStation(new_name) {}

    Hub::Hub(const SimpleStation& station) : SimpleStation(station) {}

    std::vector<std::pair<std::string, std::string>>& Hub::getTransfers()
    {
        return transfers;
    }

    const std::vector<std::pair<std::string, std::string>>& Hub::getTransfers() const
    {
        return transfers;
    }

    void Hub::printInfo(std::ostream& out)
    {
        out << "Hub Station: " << name << std::flush;
        out << "     Type: " << this->getType() << std::endl;
        out << "Transfers:" << std::endl;

        if (transfers.empty())
        {
            out << "  No transfers" << std::endl;
        }

        for (auto i = transfers.begin(); i != transfers.end(); i++)
        {
            out << "  " << i->first << ": " << i->second << std::endl;
        }

    }

    StationType Hub::getType() const
    {
        return HUB;
    }

    void Hub::addTransfer(const std::string& station, const std::string& line)
    {
        transfers.emplace_back(station, line);
    }
}
