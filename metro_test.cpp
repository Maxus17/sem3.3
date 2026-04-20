#define _CRTDBG_MAP_ALLOC
#include <cstdlib>
#include <crtdbg.h>
#include <iostream>

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DBG_NEW
#endif

#include "metro.h"
#include "line.h"
#include "simple.h"
#include <catch2/catch_test_macros.hpp>
#include <random>
#include <ctime>
#include <vector>

using namespace MetroApp;
using namespace Station;

TEST_CASE("Metro basic methods")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Add lines")
    {
        Metro metro;

        for (int i = 0; i < element_count; i++)
        {
            metro.addLine(new MetroLine("Line" + std::to_string(i)));
        }

        REQUIRE(metro.getLines().size() == element_count);
    }

    SECTION("Get lines")
    {
        Metro metro;

        for (int i = 0; i < element_count; i++)
        {
            metro.addLine(new MetroLine("Line" + std::to_string(i)));
        }

        auto lines = metro.getLines();
        REQUIRE(lines.size() == element_count);

        for (size_t i = 0; i < lines.size(); i++)
        {
            REQUIRE(lines[i]->getName() == "Line" + std::to_string(i));
        }
    }

    SECTION("Find station in lines")
    {
        Metro metro;

        MetroLine* line1 = new MetroLine("RedLine");
        MetroLine* line2 = new MetroLine("BlueLine");

        SimpleStation* station1 = new SimpleStation("Central");
        SimpleStation* station2 = new SimpleStation("North");

        line1->addStation(station1);
        line2->addStation(station2);

        metro.addLine(line1);
        metro.addLine(line2);

        MetroLine* found_line1 = nullptr;
        MetroLine* found_line2 = nullptr;

        REQUIRE(metro.findStation("Central", found_line1) == station1);
        REQUIRE(found_line1 == line1);

        REQUIRE(metro.findStation("North", found_line2) == station2);
        REQUIRE(found_line2 == line2);

        MetroLine* not_found_line = nullptr;
        REQUIRE(metro.findStation("NonExistent", not_found_line) == nullptr);
        REQUIRE(not_found_line == nullptr);
    }

    SECTION("Delete line")
    {
        Metro metro;

        for (int i = 0; i < element_count; i++)
        {
            metro.addLine(new MetroLine("Line" + std::to_string(i)));
        }

        metro.deleteLine("Line0");

        auto lines = metro.getLines();
        REQUIRE(lines.size() == element_count - 1);

        bool found = false;
        for (auto* line : lines)
        {
            if (line->getName() == "Line0")
            {
                found = true;
                break;
            }
        }
        REQUIRE_FALSE(found);
    }

    SECTION("Find station after deletion")
    {
        Metro metro;

        MetroLine* line = new MetroLine("MainLine");
        SimpleStation* station = new SimpleStation("Central");
        line->addStation(station);

        metro.addLine(line);

        MetroLine* found_line = nullptr;
        REQUIRE(metro.findStation("Central", found_line) == station);
        REQUIRE(found_line == line);

        metro.deleteLine("MainLine");

        found_line = nullptr;
        REQUIRE(metro.findStation("Central", found_line) == nullptr);
        REQUIRE(found_line == nullptr);
    }

    SECTION("Empty metro")
    {
        Metro metro;
        MetroLine* found_line = nullptr;

        REQUIRE(metro.getLines().empty());
        REQUIRE(metro.findStation("Any", found_line) == nullptr);
        REQUIRE(found_line == nullptr);
    }

    SECTION("Delete non-existent line")
    {
        Metro metro;

        for (int i = 0; i < element_count; i++)
        {
            metro.addLine(new MetroLine("Line" + std::to_string(i)));
        }

        metro.deleteLine("NonExistent");

        REQUIRE(metro.getLines().size() == element_count);
    }
}