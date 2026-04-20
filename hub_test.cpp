#define _CRTDBG_MAP_ALLOC
#include <cstdlib>
#include <crtdbg.h>
#include <iostream>

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DBG_NEW
#endif

#include "hub.h"
#include "simple.h"
#include <catch2/catch_test_macros.hpp>
#include <sstream>
#include <random>
#include <ctime>

using namespace Station;

TEST_CASE("Hub constructors")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Constructor with name")
    {
        for (int i = 0; i < element_count; i++)
        {
            Hub hub("Hub_" + std::to_string(i));
            REQUIRE(hub.getName() == "Hub_" + std::to_string(i));
            REQUIRE(hub.getType() == HUB);
            REQUIRE(hub.getTransfers().empty());
        }
    }

    SECTION("Constructor from SimpleStation")
    {
        for (int i = 0; i < element_count; i++)
        {
            SimpleStation station("Station_" + std::to_string(i));
            Hub hub(station);
            REQUIRE(hub.getName() == "Station_" + std::to_string(i));
            REQUIRE(hub.getType() == HUB);
            REQUIRE(hub.getTransfers().empty());
        }
    }
}

TEST_CASE("Hub addTransfer method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Add multiple transfers")
    {
        Hub hub("Central");

        for (int i = 0; i < element_count; i++)
        {
            hub.addTransfer("Station_" + std::to_string(i), "Line_" + std::to_string(i));
            auto transfers = hub.getTransfers();
            REQUIRE(transfers.size() == i + 1);
            REQUIRE(transfers[i].first == "Station_" + std::to_string(i));
            REQUIRE(transfers[i].second == "Line_" + std::to_string(i));
        }
    }

    SECTION("Add transfers with duplicates")
    {
        Hub hub("Hub");

        for (int i = 0; i < element_count; i++)
        {
            hub.addTransfer("SameStation", "SameLine");
            auto transfers = hub.getTransfers();
            REQUIRE(transfers.size() == i + 1);
            REQUIRE(transfers[i].first == "SameStation");
            REQUIRE(transfers[i].second == "SameLine");
        }
    }

    SECTION("Add transfers with empty strings")
    {
        Hub hub("Hub");

        for (int i = 0; i < element_count; i++)
        {
            hub.addTransfer("", "");
            auto transfers = hub.getTransfers();
            REQUIRE(transfers.size() == i + 1);
            REQUIRE(transfers[i].first == "");
            REQUIRE(transfers[i].second == "");
        }
    }
}

TEST_CASE("Hub getTransfers method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Empty transfers")
    {
        for (int i = 0; i < element_count; i++)
        {
            Hub hub("Hub_" + std::to_string(i));
            auto transfers = hub.getTransfers();
            REQUIRE(transfers.empty());
        }
    }

    SECTION("Multiple transfers")
    {
        Hub hub("MainHub");
        std::vector<std::pair<std::string, std::string>> expected;

        for (int i = 0; i < element_count; i++)
        {
            hub.addTransfer("From_" + std::to_string(i), "To_" + std::to_string(i));
            expected.emplace_back("From_" + std::to_string(i), "To_" + std::to_string(i));
        }

        auto transfers = hub.getTransfers();
        REQUIRE(transfers.size() == expected.size());

        for (size_t i = 0; i < transfers.size(); i++)
        {
            REQUIRE(transfers[i].first == expected[i].first);
            REQUIRE(transfers[i].second == expected[i].second);
        }
    }
}

TEST_CASE("Hub getType method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Type is always HUB")
    {
        for (int i = 0; i < element_count; i++)
        {
            Hub hub("Hub_" + std::to_string(i));
            REQUIRE(hub.getType() == HUB);

            for (int j = 0; j < 5; j++)
            {
                hub.addTransfer("Station_" + std::to_string(j), "Line_" + std::to_string(j));
                REQUIRE(hub.getType() == HUB);
            }
        }
    }
    SECTION("getType const method")
    {
        Hub hub("TestHub");
        hub.addTransfer("A", "B");

        const Hub& const_hub = hub;
        REQUIRE(const_hub.getType() == HUB);
    }
}

TEST_CASE("Hub printInfo method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("PrintInfo with no transfers")
    {
        std::ostringstream output;

        for (int i = 0; i < element_count; i++)
        {
            Hub hub("Hub_" + std::to_string(i));
            hub.printInfo(output);
        }

        std::string result = output.str();

        for (int i = 0; i < element_count; i++)
        {
            REQUIRE(result.find("Hub_" + std::to_string(i)) != std::string::npos);
            REQUIRE(result.find("No transfers") != std::string::npos);
        }
    }

    SECTION("PrintInfo with transfers")
    {
        std::ostringstream output;

        Hub hub("CentralHub");
        for (int i = 0; i < element_count; i++)
        {
            hub.addTransfer("Station_" + std::to_string(i), "Line_" + std::to_string(i));
        }
        hub.printInfo(output);

        std::string result = output.str();

        REQUIRE(result.find("CentralHub") != std::string::npos);
        REQUIRE(result.find("Transfers:") != std::string::npos);

        for (int i = 0; i < element_count; i++)
        {
            REQUIRE(result.find("Station_" + std::to_string(i)) != std::string::npos);
            REQUIRE(result.find("Line_" + std::to_string(i)) != std::string::npos);
        }
    }
}