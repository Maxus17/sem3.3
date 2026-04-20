#include "transfer.h"
#include<iostream>
#include <algorithm>

namespace Station
{
    TransferStation::TransferStation(const std::string& new_name) : SimpleStation(new_name) {}

    TransferStation::TransferStation(const SimpleStation& station) : SimpleStation(station) {}

    std::vector<std::string>& TransferStation::getTransferLines()
    {
        return transfer_lines;
    }

    const std::vector<std::string>& TransferStation::getTransferLines() const 
    {
        return transfer_lines;
    }

    void TransferStation::printInfo(std::ostream& out)
    {
        out << "Name of transfer: " << name << std::flush;
        out << "     Type: " << this->getType() << std::endl;
        out << "    Lines for transfer: " << std::endl;

        if (transfer_lines.empty())
        {
            out << "  No transfer lines" << std::endl;
        }

        for (auto i = transfer_lines.begin(); i != transfer_lines.end(); i++)
        {
           out << *i << std::endl;
        }
    }

    StationType TransferStation::getType() const
    {
        return TRANSFER;
    }

    void TransferStation::addTransferLine(const std::string& line)
    {
        auto orig = std::find(transfer_lines.begin(), transfer_lines.end(), line);

        if (orig == transfer_lines.end())
        {
            transfer_lines.push_back(line);
        }
    }
}
