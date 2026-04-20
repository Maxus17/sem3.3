#ifndef MENU_H
#define MENU_H

#include "metro.h"
#include "hub.h"
#include "transfer.h"
#include <mutex>
#include <unordered_map>

using namespace Station;
using namespace MetroApp;

namespace Menu
{
    void menuHelp();
    void putInMetro(Metro& metro);
    void renameStationMenu(Metro& metro);
    void deleteStationMenu(Metro& metro);
    void deleteLine(Metro& metro);
    void changeType(Metro& metro);
    void addConnection(Metro& metro);
    void deleteLineMenu(Metro& metro);
    void printMetro(Metro& metro);
    double Multithreaded(Metro& metro);
    void singleLine(MetroLine* line, Metro& metro);
    void readFile(Metro& metro, const std::string& filename);
    void findStationInTransfer(Metro& metro);
}

#endif