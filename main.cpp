#define _CRTDBG_MAP_ALLOC
#include "menu.h"
#include <cstdlib> 
#include <crtdbg.h>
#include <iostream>
#include <limits>

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DBG_NEW
#endif

using namespace Menu;

int main()
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    Metro metro;

    try
    {
        int ent = -1;

        while (ent != 0)
        {
            menuHelp();
            std::cout << "Enter your choice: ";
            std::cin >> ent;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            switch (ent)
            {
            case 1:
                putInMetro(metro);
                break;
            case 2:
                changeType(metro);
                break;
            case 3:
                renameStationMenu(metro);
                break;
            case 4:
                addConnection(metro);
                break;
            case 5:
                deleteLineMenu(metro);
                break;
            case 6:
                deleteStationMenu(metro);
                break;
            case 7:
                for (auto i = metro.getLines().begin(); i != metro.getLines().end(); i++)
                {
                    singleLine(*i, metro);
                }
                break;
            case 8:
                printMetro(metro);
                break;
            case 9:
            {
                std::string filename;
                std::cout << "Enter filename: ";
                std::getline(std::cin, filename);
                readFile(metro, filename);
                break;
            }
            case 10:
                findStationInTransfer(metro);
                break;
            case 0:
                std::cout << "Exiting..." << std::endl;
                break;
            default:
                std::cout << "Unknown command\n" << std::endl;
                break;
            }

            std::cout << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        std::cout << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}