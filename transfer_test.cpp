#define _CRTDBG_MAP_ALLOC
#include <cstdlib>
#include <crtdbg.h>
#include <iostream>

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DBG_NEW
#endif

#include "transfer.h"
#include "simple.h"
#include <catch2/catch_test_macros.hpp>
#include <sstream>
#include <random>
#include <ctime>
#include <algorithm>

using namespace Station;

TEST_CASE("TransferStation constructors")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Constructor with name")
    {
        for (int i = 0; i < element_count; i++)
        {
            std::string name = "TransferStation_" + std::to_string(i);
            TransferStation station(name);
            REQUIRE(station.getName() == name);
            REQUIRE(station.getType() == TRANSFER);
            REQUIRE(station.getTransferLines().empty());
        }
    }

    SECTION("Constructor from SimpleStation")
    {
        for (int i = 0; i < element_count; i++)
        {
            std::string name = "SimpleStation_" + std::to_string(i);
            SimpleStation simple(name);
            TransferStation station(simple);
            REQUIRE(station.getName() == name);
            REQUIRE(station.getType() == TRANSFER);
            REQUIRE(station.getTransferLines().empty());
        }
    }
}

TEST_CASE("TransferStation addTransferLine method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Add unique lines")
    {
        TransferStation station("Central");

        for (int i = 0; i < element_count; i++)
        {
            std::string line = "Line_" + std::to_string(i);
            station.addTransferLine(line);
            auto lines = station.getTransferLines();
            REQUIRE(lines.size() == i + 1);
            REQUIRE(std::find(lines.begin(), lines.end(), line) != lines.end());
        }
    }

    SECTION("Add duplicate lines")
    {
        TransferStation station("Central");
        station.addTransferLine("Red Line");
        station.addTransferLine("Blue Line");

        for (int i = 0; i < element_count; i++)
        {
            station.addTransferLine("Red Line");
            station.addTransferLine("Blue Line");
            auto lines = station.getTransferLines();
            REQUIRE(lines.size() == 2);
        }
    }

    SECTION("Mix of unique and duplicate lines")
    {
        TransferStation station("Hub");

        for (int i = 0; i < element_count; i++)
        {
            if (i % 3 == 0)
            {
                station.addTransferLine("Common Line");
            }
            else
            {
                std::string line = "Line_" + std::to_string(i);
                station.addTransferLine(line);
            }
        }

        auto lines = station.getTransferLines();
        REQUIRE(lines.size() >= 1);
        REQUIRE(std::find(lines.begin(), lines.end(), "Common Line") != lines.end());
    }
}

TEST_CASE("TransferStation getTransferLines method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Empty transfer lines")
    {
        for (int i = 0; i < element_count; i++)
        {
            TransferStation station("Station_" + std::to_string(i));
            auto lines = station.getTransferLines();
            REQUIRE(lines.empty());
        }
    }

    SECTION("Multiple transfer lines")
    {
        TransferStation station("Hub");
        std::vector<std::string> expected_lines;

        for (int i = 0; i < element_count; i++)
        {
            std::string line = "Line_" + std::to_string(i);
            station.addTransferLine(line);
            expected_lines.push_back(line);
        }


        auto lines = station.getTransferLines();
        REQUIRE(lines.size() == expected_lines.size());

        for (const auto& line : expected_lines)
        {
            REQUIRE(std::find(lines.begin(), lines.end(), line) != lines.end());
        }
    }
}

TEST_CASE("TransferStation getType method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Type is always TRANSFER")
    {
        for (int i = 0; i < element_count; i++)
        {
            std::string name = "Station_" + std::to_string(i);
            TransferStation station(name);
            REQUIRE(station.getType() == TRANSFER);

            for (int j = 0; j < 5; j++)
            {
                station.addTransferLine("Line_" + std::to_string(j));
                REQUIRE(station.getType() == TRANSFER);
            }
        }
    }
}

TEST_CASE("TransferStation printInfo method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = (std::rand() % 100) + 1;

    SECTION("PrintInfo with no transfer lines")
    {
        std::ostringstream output;

        for (int i = 0; i < element_count; i++)
        {
            TransferStation station("Station_" + std::to_string(i));
            station.printInfo(output);
        }

        std::string result = output.str();

        for (int i = 0; i < element_count; i++)
        {
            REQUIRE(result.find("Station_" + std::to_string(i)) != std::string::npos);
            REQUIRE(result.find("Lines for transfer:") != std::string::npos);
        }
    }

    SECTION("PrintInfo with transfer lines")
    {
        std::ostringstream output;

        TransferStation station("Central Hub");
        for (int i = 0; i < element_count; i++)
        {
            station.addTransferLine("Line_" + std::to_string(i));
        }
        station.printInfo(output);

        std::string result = output.str();

        REQUIRE(result.find("Central Hub") != std::string::npos);
        REQUIRE(result.find("Lines for transfer:") != std::string::npos);

        for (int i = 0; i < element_count; i++)
        {
            REQUIRE(result.find("Line_" + std::to_string(i)) != std::string::npos);
        }
    }
}