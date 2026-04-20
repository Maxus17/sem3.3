#define _CRTDBG_MAP_ALLOC
#include <cstdlib>
#include <crtdbg.h>
#include <iostream>

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DBG_NEW
#endif

#include "simple.h"
#include <catch2/catch_test_macros.hpp>
#include <sstream>
#include <random>
#include <ctime>

using namespace Station;

TEST_CASE("SimpleStation constructors and basic methods")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Constructor with name")
    {
        std::vector<SimpleStation> stations;
        for (int i = 0; i < element_count; i++)
        {
            stations.emplace_back("Station_" + std::to_string(i));
            REQUIRE(stations[i].getName() == "Station_" + std::to_string(i));
            REQUIRE(stations[i].getType() == SIMPLE);
        }
    }

    SECTION("Constructor with empty string")
    {
        std::vector<SimpleStation> stations;
        for (int i = 0; i < element_count; i++)
        {
            stations.emplace_back("");
            REQUIRE(stations[i].getName() == "");
        }
    }

    SECTION("Multiple stations with different names")
    {
        std::vector<SimpleStation> stations;
        for (int i = 0; i < element_count; i++)
        {
            std::string name = "Station_" + std::to_string(std::rand() % 10000);
            stations.emplace_back(name);
            REQUIRE(stations[i].getName() == name);
            REQUIRE(stations[i].getType() == SIMPLE);
        }
    }
}

TEST_CASE("SimpleStation setName method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Set valid name")
    {
        SimpleStation station("Initial Station");
        for (int i = 0; i < element_count; i++)
        {
            std::string new_name = "Main Station_" + std::to_string(i);
            station.setName(new_name);
            REQUIRE(station.getName() == new_name);
        }
    }

    SECTION("Set name multiple times")
    {
        SimpleStation station("Initial");
        for (int i = 0; i < element_count; i++)
        {
            std::string name = "Station_" + std::to_string(i);
            station.setName(name);
            REQUIRE(station.getName() == name);
        }
    }

    SECTION("Set name with empty string")
    {
        SimpleStation station("Initial Station");
        std::string original_name = "Initial Station";

        for (int i = 0; i < element_count; i++)
        {
            REQUIRE_THROWS_AS(station.setName(""), std::invalid_argument);
            REQUIRE(station.getName() == original_name);
        }

        station.setName("Valid Name");
        std::string new_original = "Valid Name";

        for (int i = 0; i < element_count; i++)
        {
            REQUIRE_THROWS_AS(station.setName(""), std::invalid_argument);
            REQUIRE(station.getName() == new_original);
        }
    }

    SECTION("Set name with spaces")
    {
        SimpleStation station("Initial");
        for (int i = 0; i < element_count; i++)
        {
            std::string name = "  Station " + std::to_string(i) + " with spaces  ";
            station.setName(name);
            REQUIRE(station.getName() == name);
        }
    }

    SECTION("Set very long name")
    {
        SimpleStation station("Initial");
        for (int i = 0; i < element_count; i++)
        {
            std::string long_name(1000, 'A' + (i % 26));
            station.setName(long_name);
            REQUIRE(station.getName() == long_name);
        }
    }
}

TEST_CASE("SimpleStation getType method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Type is always SIMPLE")
    {
        std::vector<SimpleStation> stations;
        for (int i = 0; i < element_count; i++)
        {
            std::string name = "Station_" + std::to_string(i);
            stations.emplace_back(name);
            REQUIRE(stations[i].getType() == SIMPLE);
        }

        for (int i = 0; i < element_count; i++)
        {
            stations[i].setName("New Name_" + std::to_string(i));
            REQUIRE(stations[i].getType() == SIMPLE);
        }
    }
}

TEST_CASE("SimpleStation comparison operator")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Operator < with different names")
    {
        SimpleStation station1("A");
        SimpleStation station2("B");
        SimpleStation station3("A");

        REQUIRE(station1 < station2);
        REQUIRE_FALSE(station2 < station1);
        REQUIRE_FALSE(station1 < station3);
    }

    SECTION("Multiple random comparisons")
    {
        std::vector<SimpleStation> stations;

        for (int i = 0; i < element_count; i++)
        {
            stations.emplace_back("Station_" + std::to_string(i));
        }

        for (int i = 0; i < element_count - 1; i++)
        {
            for (int j = i + 1; j < element_count; j++)
            {
                if (stations[i].getName() < stations[j].getName())
                {
                    REQUIRE(stations[i] < stations[j]);
                }
                else
                {
                    REQUIRE_FALSE(stations[i] < stations[j]);
                }
            }
        }
    }

    SECTION("Operator < with empty names")
    {
        SimpleStation empty1("");
        SimpleStation empty2("");
        SimpleStation nonEmpty("A");

        REQUIRE_FALSE(empty1 < empty2);
        REQUIRE(empty1 < nonEmpty);
        REQUIRE_FALSE(nonEmpty < empty1);
    }

    SECTION("Consistency with getName")
    {
        for (int i = 0; i < element_count; i++)
        {
            std::string name1 = "Name" + std::to_string(std::rand() % 100);
            std::string name2 = "Name" + std::to_string(std::rand() % 100);

            SimpleStation station1(name1);
            SimpleStation station2(name2);

            REQUIRE((station1 < station2) == (name1 < name2));
            REQUIRE((station2 < station1) == (name2 < name1));
        }
    }
}