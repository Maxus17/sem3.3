#define _CRTDBG_MAP_ALLOC
#include <cstdlib>
#include <crtdbg.h>
#include <iostream>

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DBG_NEW
#endif

#include "line.h"
#include <catch2/catch_test_macros.hpp>
#include <sstream>
#include <random>
#include <ctime>
#include <vector>

using namespace MetroApp;
using namespace Station;

TEST_CASE("MetroLine basic methods")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Constructor with name")
    {
        MetroLine line("Line_" + std::to_string(element_count));
        REQUIRE(line.getName() == "Line_" + std::to_string(element_count));
    }

    SECTION("Set name multiple times")
    {
        MetroLine line("Line0");
        for (int i = 0; i < element_count; i++)
        {
            line.setName("Line" + std::to_string(i));
            REQUIRE(line.getName() == "Line" + std::to_string(i));
        }
    }

    SECTION("Add stations")
    {
        MetroLine line("RedLine");

        for (int i = 0; i < element_count; i++)
        {
            SimpleStation* station = new SimpleStation("Stat" + std::to_string(i));
            line.addStation(station);
        }

        REQUIRE(line.getTableOfStations().getFilled() == element_count);
    }

    SECTION("View stations")
    {
        MetroLine line("MainLine");
        std::ostringstream output;

        for (int i = 0; i < element_count; i++)
        {
            SimpleStation* station = new SimpleStation("Stat" + std::to_string(i));
            line.addStation(station);
        }

        line.viewStations(output);
        std::string result = output.str();

        for (int i = 0; i < element_count; i++)
        {
            REQUIRE(result.find("Stat" + std::to_string(i)) != std::string::npos);
        }
    }

    SECTION("Empty table")
    {
        MetroLine line("EmptyLine");
        REQUIRE(line.getTableOfStations().getFilled() == 0);
        REQUIRE(line.getTableOfStations().getSize() == 0);
    }
}