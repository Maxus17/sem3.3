#include "menu.h"
#include<iostream>
#include<limits>
#include <thread>
#include <fstream>
#include <chrono>

namespace Menu
{
    static SimpleStation* stationSearch(Metro& metro, const std::string& station_name,
        const std::string& line_name, MetroLine*& found_line)
    {
        auto lines = metro.getLines();

        for (auto i = lines.begin(); i != lines.end(); ++i)
        {
            if ((*i)->getName() == line_name)
            {
                try
                {
                    size_t index = (*i)->getTableOfStations().findElement(station_name);
                    found_line = *i;
                    return (*i)->getTableOfStations().getElement(index);
                }
                catch (const std::exception& e)
                {
                    found_line = nullptr;
                    return nullptr;
                }
            }
        }
        found_line = nullptr;
        return nullptr;
    }

    void menuHelp()
    {
        std::cout << "=== Metro System Management ===\n"
            << "1) Add station to metro\n"
            << "2) Change type of station\n"
            << "3) Rename station\n"
            << "4) Add connection between stations\n"
            << "5) Delete line(break)\n"
            << "6) Delete station(break)\n"
            << "7) Fix metro\n"
            << "8) Print all info\n"
            << "9) Read from file\n"
            << "10) finst station in transfers\n"
            << "0) Exit\n" << std::endl;
    }

    void putInMetro(Metro& metro)
    {
        std::string line_name;
        std::cout << "Enter metro line name: ";
        std::getline(std::cin, line_name);

        MetroLine* found_line = nullptr;
        auto lines = metro.getLines();

        for (auto i = lines.begin(); i != lines.end(); i++)
        {
            if ((*i)->getName() == line_name)
            {
                found_line = *i;
                break;
            }
        }

        if (!found_line)
        {
            found_line = new MetroLine(line_name);
            metro.addLine(found_line);
            std::cout << "Created new metro line: " << line_name << std::endl;
        }
        else
        {
            std::cout << "Found existing metro line: " << line_name << std::endl;
        }

        std::string station_name;
        std::cout << "Enter station name: ";
        std::getline(std::cin, station_name);

        int type;
        std::cout << "Select station type:\n"
            << "1) SIMPLE\n"
            << "2) TRANSFER\n"
            << "3) HUB\n"
            << "Enter type (1-3): ";
        std::cin >> type;

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        SimpleStation* station = nullptr;

        switch (type)
        {
        case 1:
            station = new SimpleStation(station_name);
            break;

        case 2:
            station = new TransferStation(station_name);
            break;

        case 3:
            station = new Hub(station_name);
            break;

        default:
            std::cout << "Invalid station type! Using SIMPLE as default." << std::endl;
            station = new Station::SimpleStation(station_name);
            break;
        }

        try
        {
            found_line->addStation(station);

            std::cout << "Station '" << station_name << "' (" << station->getType()
                << ") added to line '" << line_name << "' successfully!" << std::endl;
        }
        catch (const std::exception& e)
        {
            std::cout << "Error adding station: " << e.what() << std::endl;
            delete station;
        }
    }

    void changeType(Metro& metro)
    {
        std::string station_name;
        std::cout << "Enter station name to change type: ";
        std::getline(std::cin, station_name);

        std::string line_name;
        std::cout << "Enter line name: ";
        std::getline(std::cin, line_name);

        MetroLine* found_line = nullptr;
        SimpleStation* station = stationSearch(metro, station_name, line_name, found_line);

        if (!station || !found_line)
        {
            std::cout << "Station '" << station_name << "' not found in line '" << line_name << "'!" << std::endl;
            return;
        }

        int new_type;
        std::cout << "Select new station type:\n"
            << "1) SIMPLE\n"
            << "2) TRANSFER\n"
            << "3) HUB\n"
            << "Enter type (1-3): ";
        std::cin >> new_type;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        StationType current_type = station->getType();
        StationType target_type;

        switch (new_type)
        {
        case 1: target_type = Station::SIMPLE; break;
        case 2: target_type = Station::TRANSFER; break;
        case 3: target_type = Station::HUB; break;
        default:
            std::cout << "Invalid station type!" << std::endl;
            return;
        }

        if (current_type == target_type)
        {
            std::cout << "Station is already of that type!" << std::endl;
            return;
        }

        try
        {
            auto& table = found_line->getTableOfStations();
            SimpleStation* new_station = nullptr;

            switch (target_type)
            {
            case Station::SIMPLE:
                new_station = new SimpleStation(SimpleStation::changeType<SimpleStation>(*station));
                break;
            case Station::TRANSFER:
                new_station = new TransferStation(SimpleStation::changeType<TransferStation>(*station));
                break;
            case Station::HUB:
                new_station = new Hub(SimpleStation::changeType<Hub>(*station));
                break;
            }

            if (!new_station)
            {
                std::cout << "Error creating new station!" << std::endl;
                return;
            }

            table.deleteElement(station_name);
            table.addElement(new_station);

            std::cout << "Station '" << station_name << "' type changed from ";
            switch (current_type)
            {
            case Station::SIMPLE: std::cout << "SIMPLE"; break;
            case Station::TRANSFER: std::cout << "TRANSFER"; break;
            case Station::HUB: std::cout << "HUB"; break;
            }
            std::cout << " to ";
            switch (target_type)
            {
            case Station::SIMPLE: std::cout << "SIMPLE"; break;
            case Station::TRANSFER: std::cout << "TRANSFER"; break;
            case Station::HUB: std::cout << "HUB"; break;
            }
            std::cout << " successfully!" << std::endl;
        }
        catch (const std::exception& e)
        {
            std::cout << "Error changing station type: " << e.what() << std::endl;
        }
    }

    void deleteStationMenu(Metro& metro)
    {
        auto& lines = metro.getLines();

        std::string line_name;
        std::cout << "\nEnter line name: ";
        std::getline(std::cin, line_name);

        if (line_name.empty())
        {
            std::cout << "Line name can't be empty" << std::endl;
            return;
        }

        bool line_found = false;
        for (auto line = lines.begin(); line != lines.end(); line++)
        {
            if (*line && (*line)->getName() == line_name)
            {
                line_found = true;
                break;
            }
        }

        if (!line_found)
        {
            std::cout << "There is no line: " << line_name << std::endl;
            return;
        }

        std::string station_name;
        std::cout << "Enter station name to delete: ";
        std::getline(std::cin, station_name);

        if (station_name.empty())
        {
            std::cout << "Station name can't be empty" << std::endl;
            return;
        }

        try
        {
            metro.deleteStation(line_name, station_name);
            std::cout << "Station '" << station_name << "' deleted from line '" << line_name << "'!" << std::endl;
        }
        catch (const std::invalid_argument& e)
        {
            std::cout << "Error: " << e.what() << std::endl;
        }
    }

    void renameStationMenu(Metro& metro)
    {
        std::string old_name;
        std::cout << "\nEnter current station name: ";
        std::getline(std::cin, old_name);

        std::string line_name;
        std::cout << "Enter line name: ";
        std::getline(std::cin, line_name);

        if (old_name.empty() || line_name.empty())
        {
            std::cout << "Line name can't be empty" << std::endl;
            return;
        }

        std::string new_name;
        std::cout << "Enter new station name: ";
        std::getline(std::cin, new_name);

        if (new_name.empty())
        {
            std::cout << "New station name can't be empty" << std::endl;
            return;
        }

        if (old_name == new_name)
        {
            std::cout << "Station already has this name!" << std::endl;
            return;
        }

        MetroLine* found_line;
        SimpleStation* station = stationSearch(metro, old_name, line_name, found_line);

        if (!station || !found_line)
        {
            std::cout << "Station '" << old_name << "' not found in line '" << line_name << "'!" << std::endl;
            return;
        }

        try
        {
            found_line->getTableOfStations().findElement(new_name);
            std::cout << "Error: Station with name '" << new_name << "' already exists in line '" << line_name << "'!" << std::endl;
            return;
        }
        catch (const std::invalid_argument&) {}

   
        SimpleStation* station_copy = nullptr;
        StationType station_type = station->getType();

        if (station_type == Station::TRANSFER)
        {
            auto* transfer_station = dynamic_cast<TransferStation*>(station);
            station_copy = new TransferStation(new_name);

            auto& new_transfers = dynamic_cast<TransferStation*>(station_copy)->getTransferLines();
            auto& old_transfers = transfer_station->getTransferLines();
            new_transfers = old_transfers;
        }
        else if (station_type == Station::HUB)
        {
            auto* hub_station = dynamic_cast<Hub*>(station);
            station_copy = new Hub(new_name);

            auto& new_transfers = dynamic_cast<Hub*>(station_copy)->getTransfers();
            auto& old_transfers = hub_station->getTransfers();
            new_transfers = old_transfers;
        }
        else
        {
            station_copy = new Station::SimpleStation(new_name);
        }

        try
        {
            auto& station_table = found_line->getTableOfStations();
            station_table.deleteElement(old_name);
            found_line->addStation(station_copy);
            std::cout << "Station renamed from '" << old_name << "' to '" << new_name << "'!" << std::endl;
        }
        catch (const std::exception& e)
        {
            std::cout << "Error: " << e.what() << std::endl;
            delete station_copy; 
        }
    }

    void addConnection(Metro& metro)
    {
        std::string from_name, from_line_name, to_name, to_line_name;

        std::cout << "Enter first station name (from): ";
        std::getline(std::cin, from_name);
        std::cout << "Enter first station line (from): ";
        std::getline(std::cin, from_line_name);

        std::cout << "Enter second station name (to): ";
        std::getline(std::cin, to_name);
        std::cout << "Enter second station line (to): ";
        std::getline(std::cin, to_line_name);

        MetroLine* from_line;
        MetroLine* to_line;

        SimpleStation* from_station = stationSearch(metro, from_name, from_line_name, from_line);
        SimpleStation* to_station = stationSearch(metro, to_name, to_line_name, to_line);

        if (!from_station || !to_station || from_line_name == to_line_name)
        {
            std::cout << "One or both stations not found!" << std::endl;
            return;
        }

        if (from_station->getType() == SIMPLE || to_station->getType() == SIMPLE)
        {
            std::cout << "Cannot add transfer connection: SIMPLE stations cannot have transfers!" << std::endl;
            return;
        }

        try
        {
            if (from_station->getType() == TRANSFER)
            {
                auto* transfer_station = dynamic_cast<TransferStation*>(from_station);
                if (!transfer_station)
                {
                    std::cout << "Type conversion error!" << std::endl;
                    return;
                }

                if ((to_station->getType() != TRANSFER) || (from_name != to_name))
                {
                    std::cout << "Second station must be transfer too or not same name" << std::endl;
                    return;
                }

                auto* transfer_to_station = dynamic_cast<TransferStation*>(to_station);

                if (transfer_station->getTransferLines().size() >= 3)
                {
                    std::cout << "Cannot add transfer: station already has maximum (3) transfers!" << std::endl;
                    return;
                }

                if (!to_line)
                {
                    std::cout << "Cannot determine line for transfer!" << std::endl;
                    return;
                }

                std::string line_to = to_line->getName();
                transfer_station->addTransferLine(line_to);

                std::string line_from = from_line->getName();
                transfer_to_station->addTransferLine(line_from);

                std::cout << "Added transfer to line '" << line_to
                    << "' from station '" << from_name << "'" << std::endl;
            }
            else if (from_station->getType() == HUB)
            {
                auto* hub_station = dynamic_cast<Hub*>(from_station);
                if (!hub_station)
                {
                    std::cout << "Type conversion error!" << std::endl;
                    return;
                }

                if ((to_station->getType() != HUB))
                {
                    std::cout << "Second station must be hub too!" << std::endl;
                    return;
                }

                auto* hub_to_station = dynamic_cast<Hub*>(to_station);

                if (hub_station->getTransfers().size() >= 3)
                {
                    std::cout << "Cannot add transfer: station already has maximum (3) transfers!" << std::endl;
                    return;
                }

                if (hub_to_station->getTransfers().size() >= 3)
                {
                    std::cout << "Cannot add transfer: target station already has maximum (3) transfers!" << std::endl;
                    return;
                }

                if (!from_line || !to_line)
                {
                    std::cout << "Cannot determine line for HUB transfer!" << std::endl;
                    return;
                }

                std::string line_from = from_line->getName();
                std::string line_to = to_line->getName();

                hub_station->addTransfer(to_name, line_to);
                hub_to_station->addTransfer(from_name, line_from);

                std::cout << "Added transfer from hub '" << from_name
                    << "' (" << line_from << ") to station '" << to_name
                    << "' (" << line_to << ")" << std::endl;
            }
        }
        catch (const std::exception& e)
        {
            std::cout << "Error adding transfer: " << e.what() << std::endl;
        }
    }

    void deleteLineMenu(Metro& metro)
    {

        auto& lines = metro.getLines();

        std::string line_name;
        std::cout << "\nEnter line name for delete: ";
        std::getline(std::cin, line_name);

        if (line_name.empty())
        {
            std::cout << "Name can`t be empty" << std::endl;
            return;
        }

        bool found = false;
        for (auto line = lines.begin(); line != lines.end(); line++)
        {
            if (*line && (*line)->getName() == line_name)
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            std::cout << "There is no line: " << line_name << std::endl;
            return;
        }

        metro.deleteLine(line_name);
        std::cout << "Line'" << line_name << "' deleted!" << std::endl;
    }

    void printMetro(Metro& metro)
    {
        auto& lines = metro.getLines();

        if (lines.empty())
        {
            std::cout << "Metro system is empty!" << std::endl;
            return;
        }

        std::cout << "=== METRO SYSTEM ===\n" << std::endl;

        for (auto i = lines.begin(); i != lines.end(); i++)
        {
            std::cout << "LINE: " << (*i)->getName() << "\n";
            std::cout << "------------------------\n";

            (*i)->viewStations(std::cout);
            std::cout << std::endl;
        }
    }

    bool canConnection(SimpleStation* from_station, SimpleStation* to_station, const MetroLine* from_line,
        const MetroLine* to_line, const std::string& from_name, const std::string& to_name)
    {
        if (!from_station || !to_station || !from_line || !to_line)
        {
            return false;
        }

        if (from_station->getType() == SIMPLE || to_station->getType() == SIMPLE)
        {
            return false;
        }

        if (from_station->getType() == TRANSFER)
        {
            if (to_station->getType() != TRANSFER)
            {
                return false;
            }

            if (from_name != to_name)
            {
                return false;
            }

            auto* transfer_from = dynamic_cast<TransferStation*>(from_station);
            auto* transfer_to = dynamic_cast<TransferStation*>(to_station);

            if (!transfer_from || !transfer_to)
            {
                return false;
            }

            bool has_forward = false;
            bool has_backward = false;

            for (const auto& line : transfer_from->getTransferLines())
            {
                if (line == to_line->getName())
                {
                    has_forward = true;
                    break;
                }
            }

            for (const auto& line : transfer_to->getTransferLines())
            {
                if (line == from_line->getName())
                {
                    has_backward = true;
                    break;
                }
            }

            return has_forward && has_backward;
        }
        else if (from_station->getType() == HUB)
        {
            if (to_station->getType() != HUB)
            {
                return false;
            }

            auto* hub_from = dynamic_cast<Hub*>(from_station);
            auto* hub_to = dynamic_cast<Hub*>(to_station);

            if (!hub_from || !hub_to)
            {
                return false;
            }

            bool has_forward = false;
            bool has_backward = false;

            for (const auto& transfer : hub_from->getTransfers())
            {
                if (transfer.first == to_name && transfer.second == to_line->getName())
                {
                    has_forward = true;
                    break;
                }
            }

            for (const auto& transfer : hub_to->getTransfers())
            {
                if (transfer.first == from_name && transfer.second == from_line->getName())
                {
                    has_backward = true;
                    break;
                }
            }

            return has_forward && has_backward;
        }

        return false;
    }

    static void validateLine(MetroLine* line, Metro& metro, std::unordered_map<std::string, std::mutex*>& mutex_map)
    {
        if (!line) return;

        const std::string current_line_name = line->getName();

        auto& table = line->getTableOfStations();

        auto current_mutex_it = mutex_map.find(current_line_name);
        if (current_mutex_it == mutex_map.end()) return;

        std::mutex& current_mutex = *(current_mutex_it->second);
        std::unique_lock<std::mutex> target_lock(current_mutex);

        for (size_t station_idx = 0; station_idx < table.getFilled(); station_idx++)
        {
            SimpleStation* station_ptr = table.getElement(station_idx);
            if (!station_ptr) continue;

            if (station_ptr->getType() == TRANSFER)
            {
                auto ts = dynamic_cast<TransferStation*>(station_ptr);
                if (!ts) continue;

                std::string station_name = station_ptr->getName();
                auto& transfer_lines = ts->getTransferLines();

                for (size_t i = 0; i < transfer_lines.size(); i++)
                {
                    std::string target_line_name = transfer_lines[i];
                    MetroLine* found_line = nullptr;

                    auto all_lines = metro.getLines();
                    for (size_t line_idx = 0; line_idx < all_lines.size(); line_idx++)
                    {
                        if (all_lines[line_idx] && all_lines[line_idx]->getName() == target_line_name)
                        {
                            found_line = all_lines[line_idx];
                            break;
                        }
                    }

                    if (!found_line)
                    {
                        transfer_lines.erase(transfer_lines.begin() + i);
                        i--; 
                        continue;
                    }

                    MetroLine* target_line = found_line;
                    SimpleStation* target_station = nullptr;

                    try
                    {
                        size_t pos = target_line->getTableOfStations().findElement(station_name);
                        target_station = target_line->getTableOfStations().getElement(pos);
                    }
                    catch (...)
                    {
                        target_station = nullptr;
                    }

                    if (!canConnection(station_ptr, target_station, line, target_line,
                        station_name, station_name))
                    {
                        auto target_ts = dynamic_cast<TransferStation*>(target_station);

                        transfer_lines.erase(transfer_lines.begin() + i);
                        i--;

                        if (target_ts)
                        {
                            auto& target_transfers = target_ts->getTransferLines();
                            for (size_t j = 0; j < target_transfers.size(); j++)
                            {
                                if (target_transfers[j] == current_line_name)
                                {
                                    target_transfers.erase(target_transfers.begin() + j);
                                    j--;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            else if (station_ptr->getType() == HUB)
            {
                auto hs = dynamic_cast<Hub*>(station_ptr);
                if (!hs) continue;

                std::string station_name = station_ptr->getName();
                auto& transfers = hs->getTransfers();

                for (size_t i = 0; i < transfers.size(); i++)
                {
                    std::string target_station_name = transfers[i].first;
                    std::string target_line_name = transfers[i].second;
                    MetroLine* tmp_line = nullptr;

                    SimpleStation* target_station = metro.findStation(target_station_name, tmp_line);

                    if (!target_station || !tmp_line)
                    {
                        transfers.erase(transfers.begin() + i);
                        i--;
                        continue;
                    }

                    MetroLine* target_line = tmp_line;

                    bool correct_line = false;
                    auto all_lines = metro.getLines();
                    for (size_t line_idx = 0; line_idx < all_lines.size(); line_idx++)
                    {
                        if (all_lines[line_idx] && all_lines[line_idx]->getName() == target_line_name)
                        {
                            try
                            {
                                size_t pos = all_lines[line_idx]->getTableOfStations().findElement(target_station_name);
                                SimpleStation* check_station = all_lines[line_idx]->getTableOfStations().getElement(pos);
                                if (check_station == target_station)
                                {
                                    correct_line = true;
                                    break;
                                }
                            }
                            catch (...)
                            {
                                continue;
                            }
                        }
                    }

                    if (!correct_line)
                    {
                        transfers.erase(transfers.begin() + i);
                        i--;
                        continue;
                    }

                    if (!canConnection(station_ptr, target_station, line, target_line,
                        station_name, target_station_name))
                    {
                        auto target_hub = dynamic_cast<Hub*>(target_station);

                        transfers.erase(transfers.begin() + i);
                        i--;

                        if (target_hub)
                        {
                            auto& target_transfers = target_hub->getTransfers();
                            for (size_t j = 0; j < target_transfers.size(); j++)
                            {
                                if (target_transfers[j].first == station_name &&
                                    target_transfers[j].second == current_line_name)
                                {
                                    target_transfers.erase(target_transfers.begin() + j);
                                    j--;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    double Multithreaded(Metro& metro)
    {
        auto& lines = metro.getLines();
        if (lines.empty()) return 0.0;

        unsigned int available_threads = std::thread::hardware_concurrency();
        if (available_threads == 0) available_threads = 3;
        size_t threads_to_use = std::min(static_cast<size_t>(available_threads), lines.size());

        std::vector<std::mutex> line_mutexes(lines.size());

        std::unordered_map<std::string, std::mutex*> mutex_map;
        for (size_t i = 0; i < lines.size(); i++) 
        {
            mutex_map[lines[i]->getName()] = &line_mutexes[i];
        }

        auto start = std::chrono::high_resolution_clock::now();

        std::vector<std::thread> threads;
        size_t lines_per_thread = lines.size() / threads_to_use;
        size_t remaining_lines = lines.size() % threads_to_use;
        size_t line_index = 0;

        for (size_t i = 0; i < threads_to_use; ++i)
        {
            size_t start_line = line_index;
            size_t end_line = start_line + lines_per_thread;
            if (i < remaining_lines) end_line += 1;

            threads.emplace_back([&metro, &lines, start_line, end_line, &mutex_map]()
                {
                    for (size_t j = start_line; j < end_line; ++j)
                    {
                        validateLine(lines[j], metro, mutex_map);
                    }
                });

            line_index = end_line;
        }

        for (auto& thread : threads) {
            thread.join();
        }

        auto end = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<double, std::milli>(end - start).count();
    }

    void singleLine(MetroLine* line, Metro& metro)
    {
        if (!line) return;

        auto& table = line->getTableOfStations();
        std::string current_line_name = line->getName();

        for (size_t station_idx = 0; station_idx < table.getFilled(); station_idx++)
        {
            SimpleStation* station_ptr = table.getElement(station_idx);
            if (!station_ptr) continue;

            if (station_ptr->getType() == TRANSFER)
            {
                auto ts = dynamic_cast<TransferStation*>(station_ptr);
                if (!ts) continue;

                std::string station_name = station_ptr->getName();
                auto& transfer_lines = ts->getTransferLines();

                for (size_t i = 0; i < transfer_lines.size(); i++)
                {
                    std::string target_line_name = transfer_lines[i];
                    MetroLine* found_line = nullptr;

                    auto all_lines = metro.getLines();
                    for (size_t line_idx = 0; line_idx < all_lines.size(); line_idx++)
                    {
                        if (all_lines[line_idx] && all_lines[line_idx]->getName() == target_line_name)
                        {
                            found_line = all_lines[line_idx];
                            break;
                        }
                    }

                    if (!found_line)
                    {
                        transfer_lines.erase(transfer_lines.begin() + i);
                        i--;
                        continue;
                    }

                    MetroLine* target_line = found_line;
                    SimpleStation* target_station = nullptr;

                    try
                    {
                        size_t pos = target_line->getTableOfStations().findElement(station_name);
                        target_station = target_line->getTableOfStations().getElement(pos);
                    }
                    catch (...)
                    {
                        target_station = nullptr;
                    }

                    if (!canConnection(station_ptr, target_station, line, target_line,
                        station_name, station_name))
                    {
                        auto target_ts = dynamic_cast<TransferStation*>(target_station);

                        transfer_lines.erase(transfer_lines.begin() + i);
                        i--;

                        if (target_ts)
                        {
                            auto& target_transfers = target_ts->getTransferLines();
                            for (size_t j = 0; j < target_transfers.size(); j++)
                            {
                                if (target_transfers[j] == current_line_name)
                                {
                                    target_transfers.erase(target_transfers.begin() + j);
                                    j--;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            else if (station_ptr->getType() == HUB)
            {
                auto hs = dynamic_cast<Hub*>(station_ptr);
                if (!hs) continue;

                std::string station_name = station_ptr->getName();
                auto& transfers = hs->getTransfers();

                for (size_t i = 0; i < transfers.size(); i++)
                {
                    std::string target_station_name = transfers[i].first;
                    std::string target_line_name = transfers[i].second;
                    MetroLine* tmp_line = nullptr;

                    SimpleStation* target_station = metro.findStation(target_station_name, tmp_line);

                    if (!target_station || !tmp_line)
                    {
                        transfers.erase(transfers.begin() + i);
                        i--;
                        continue;
                    }

                    MetroLine* target_line = tmp_line;

                    bool correct_line = false;
                    auto all_lines = metro.getLines();
                    for (size_t line_idx = 0; line_idx < all_lines.size(); line_idx++)
                    {
                        if (all_lines[line_idx] && all_lines[line_idx]->getName() == target_line_name)
                        {
                            try
                            {
                                size_t pos = all_lines[line_idx]->getTableOfStations().findElement(target_station_name);
                                SimpleStation* check_station = all_lines[line_idx]->getTableOfStations().getElement(pos);
                                if (check_station == target_station)
                                {
                                    correct_line = true;
                                    break;
                                }
                            }
                            catch (...)
                            {
                                continue;
                            }
                        }
                    }

                    if (!correct_line)
                    {
                        transfers.erase(transfers.begin() + i);
                        i--;
                        continue;
                    }

                    if (!canConnection(station_ptr, target_station, line, target_line,
                        station_name, target_station_name))
                    {
                        auto target_hub = dynamic_cast<Hub*>(target_station);

                        transfers.erase(transfers.begin() + i);
                        i--;

                        if (target_hub)
                        {
                            auto& target_transfers = target_hub->getTransfers();
                            for (size_t j = 0; j < target_transfers.size(); j++)
                            {
                                if (target_transfers[j].first == station_name &&
                                    target_transfers[j].second == current_line_name)
                                {
                                    target_transfers.erase(target_transfers.begin() + j);
                                    j--;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    void readFile(Metro& metro, const std::string& filename)
    {
        std::ifstream file(filename);
        if (!file.is_open())
        {
            std::cout << "Error: Cannot open file " << filename << std::endl;
            return;
        }

        int line_count;
        file >> line_count;
        file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        for (int i = 0; i < line_count; i++)
        {
            std::string line_name;
            std::getline(file, line_name);

            MetroLine* metro_line = new MetroLine(line_name);

            int station_count;
            file >> station_count;
            file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            for (int j = 0; j < station_count; j++)
            {
                int station_type;
                std::string station_name;

                file >> station_type >> station_name;
                file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                SimpleStation* station = nullptr;

                switch (station_type)
                {
                case 1:
                    station = new SimpleStation(station_name);
                    break;

                case 2:
                    station = new TransferStation(station_name);
                    break;

                case 3:
                    station = new Hub(station_name);
                    break;

                default:
                    std::cout << "Warning: Unknown station type " << station_type
                        << " for station " << station_name << ". Using SIMPLE." << std::endl;
                    station = new SimpleStation(station_name);
                    break;
                }

                if (station)
                {
                    metro_line->addStation(station);
                }
            }

            metro.addLine(metro_line);
        }

        file.close();
        std::cout << "Metro data loaded from " << filename << " successfully!" << std::endl;
    }

    void findStationInTransfer(Metro& metro)
    {
        std::string transfer_line_name;
        std::cout << "\nEnter transfer line name to search for: ";
        std::getline(std::cin, transfer_line_name);

        if (transfer_line_name.empty())
        {
            std::cout << "Transfer line name can't be empty" << std::endl;
            return;
        }

        auto& lines = metro.getLines();
        std::vector<std::string> found_stations;

        for (auto line = lines.begin(); line != lines.end(); ++line)
        {
            if (!*line) continue;

            auto& station_table = (*line)->getTableOfStations();

            for (size_t i = 0; i < station_table.getFilled(); i++)
            {
                SimpleStation* station = station_table.getElement(i);

                if (station->getType() == Station::TRANSFER)
                {
                    const auto* transfer_station = dynamic_cast<const TransferStation*>(station);
                    if (transfer_station)
                    {
                        const auto& transfer_lines = transfer_station->getTransferLines();

                        for (const auto& line_name : transfer_lines)
                        {
                            if (line_name == transfer_line_name)
                            {
                                found_stations.push_back(station->getName() + " (in line: " + (*line)->getName() + ")");
                                break; 
                            }
                        }
                    }
                }
                else if (station->getType() == Station::HUB)
                {
                    const auto* hub_station = dynamic_cast<const Hub*>(station);
                    if (hub_station)
                    {
                        const auto& transfers = hub_station->getTransfers();

                        for (const auto& transfer : transfers)
                        {
                            if (transfer.second == transfer_line_name)
                            {
                                found_stations.push_back(station->getName() + " (in line: " + (*line)->getName() + ")");
                                break; 
                            }
                        }
                    }
                }
            }
        }

        if (found_stations.empty())
        {
            std::cout << "No stations found with transfer to line '" << transfer_line_name << "'" << std::endl;
        }
        else
        {
            std::cout << "\nStations with transfer to line '" << transfer_line_name << "':" << std::endl;
            for (const auto& station_info : found_stations)
            {
                std::cout << "  - " << station_info << std::endl;
            }
            std::cout << "Total found: " << found_stations.size() << " station(s)" << std::endl;
        }
    }
}