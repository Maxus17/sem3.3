#define _CRTDBG_MAP_ALLOC
#include <cstdlib>
#include <crtdbg.h>

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DBG_NEW
#endif

#include "simple.h"
#include "table.h"
#include <catch2/catch_test_macros.hpp>
#include <random>
#include <ctime>
#include <vector>

using namespace Station;

TEST_CASE("Table basic methods") {
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Empty table") {
        Table<SimpleStation> table;
        REQUIRE_THROWS_AS(table.findElement("nonexistent"), std::invalid_argument);
        REQUIRE(table.getFilled() == 0);
        REQUIRE(table.getSize() == 0);
    }

    SECTION("Add single station")
    {
        Table<SimpleStation> table;
        SimpleStation* station = new SimpleStation("Stat1");

        table.addElement(station);

        REQUIRE(table.getFilled() == 1);
        REQUIRE(table.getSize() >= 1);
        REQUIRE(table.getElement(0) != nullptr);
        REQUIRE(table.getElement(0)->getName() == "Stat1");
    }

    SECTION("Add multiple stations")
    {
        Table<SimpleStation> table;

        for (int i = 0; i < element_count; i++)
        {
            table.addElement(new SimpleStation("Stat" + std::to_string(i)));
        }

        REQUIRE(table.getFilled() == element_count);
        REQUIRE(table.getSize() >= element_count);
    }
}

TEST_CASE("Table findElement method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Find existing element")
    {
        Table<SimpleStation> table;

        for (int i = 0; i < element_count; i++)
        {
            table.addElement(new SimpleStation("Stat" + std::to_string(i)));
        }

        for (int i = 0; i < element_count; i++)
        {
            size_t pos = table.findElement("Stat" + std::to_string(i));
            REQUIRE(pos < table.getFilled());
            REQUIRE(table.getElement(pos)->getName() == "Stat" + std::to_string(i));
        }
    }

    SECTION("Find not existing element")
    {
        Table<SimpleStation> table;

        for (int i = 0; i < element_count; i++)
        {
            table.addElement(new SimpleStation("Stat" + std::to_string(i)));
        }

        REQUIRE_THROWS_AS(table.findElement("X"), std::invalid_argument);
    }
}

TEST_CASE("Table deleteElement method") {
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Delete middle element")
    {
        Table<SimpleStation> table;

        for (int i = 0; i < element_count; i++)
        {
            table.addElement(new SimpleStation("Stat" + std::to_string(i)));
        }

        table.deleteElement("Stat0");
        REQUIRE(table.getFilled() == element_count - 1);
        REQUIRE_THROWS_AS(table.findElement("Stat0"), std::invalid_argument);
    }

    SECTION("Delete non-existent element")
    {
        Table<SimpleStation> table;

        for (int i = 0; i < element_count; i++)
        {
            table.addElement(new SimpleStation("Stat" + std::to_string(i)));
        }

        REQUIRE_THROWS_AS(table.deleteElement("X"), std::invalid_argument);
        REQUIRE(table.getFilled() == element_count);
    }

    SECTION("Delete all elements")
    {
        Table<SimpleStation> table;

        for (int i = 0; i < element_count; i++)
        {
            table.addElement(new SimpleStation("Stat" + std::to_string(i)));
        }

        for (int i = 0; i < element_count; i++)
        {
            table.deleteElement("Stat" + std::to_string(i));
            REQUIRE(table.getFilled() == element_count - i - 1);
        }

        REQUIRE(table.getFilled() == 0);
    }
}

TEST_CASE("Table getElement method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Valid index")
    {
        Table<SimpleStation> table;

        for (int i = 0; i < element_count; i++)
        {
            std::string name;
            if (i < 10) name = "Stat00" + std::to_string(i);
            else if (i < 100) name = "Stat0" + std::to_string(i);
            table.addElement(new SimpleStation(name));
        }

        Iterator<SimpleStation> iter = table.begin();
        SimpleStation* station;
        int count = 0;
        while ((station = iter.moveToNext()) != nullptr)
        {
            REQUIRE(station->getName().find("Stat") == 0);
            count++;
        }
        REQUIRE(count == element_count);
    }

    SECTION("Invalid index") {
        Table<SimpleStation> table;

        for (int i = 0; i < element_count; i++)
        {
            table.addElement(new SimpleStation("Stat" + std::to_string(i)));
        }

        REQUIRE_THROWS_AS(table.getElement(element_count + 10), std::out_of_range);
    }

    SECTION("Index equal to size") {
        Table<SimpleStation> table;

        for (int i = 0; i < element_count; i++)
        {
            table.addElement(new SimpleStation("Stat" + std::to_string(i)));
        }

        REQUIRE_THROWS_AS(table.getElement(table.getSize()), std::out_of_range);
    }
}

TEST_CASE("Table iterator")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Iterate with begin() and end()")
    {
        Table<SimpleStation> table;

        std::vector<std::string> added_names;
        for (int i = 0; i < element_count; i++)
        {
            std::string name = "Stat" + std::to_string(i);
            table.addElement(new SimpleStation(name));
            added_names.push_back(name);
        }

        std::sort(added_names.begin(), added_names.end());

        size_t idx = 0;
        for (auto it = table.begin(); SimpleStation *elem = it.moveToNext();)
        {
            REQUIRE(elem->getName() == added_names[idx]);
            idx++;
        }
        REQUIRE(idx == element_count);
    }

    SECTION("Range-based for loop simulation")
    {
        Table<SimpleStation> table;

        for (int i = 0; i < element_count; i++)
        {
            table.addElement(new SimpleStation("Stat" + std::to_string(i)));
        }

        Iterator<SimpleStation> it = table.begin();
        int count = 0;
        while (it.moveToNext() != nullptr)
        {
            count++;
        }
        REQUIRE(count == element_count);
    }

    SECTION("Empty table iterator")
    {
        Table<SimpleStation> table;
        Iterator<SimpleStation> begin_it = table.begin();
        Iterator<SimpleStation> end_it = table.end();

        REQUIRE(begin_it.moveToNext() == nullptr);
        REQUIRE(end_it.moveToNext() == nullptr);
    }

    SECTION("Multiple iterations")
    {
        Table<SimpleStation> table;

        for (int i = 0; i < element_count; i++)
        {
            table.addElement(new SimpleStation("Stat" + std::to_string(i)));
        }

        Iterator<SimpleStation> it1 = table.begin();
        Iterator<SimpleStation> it2 = table.begin();

        SimpleStation* elem1;
        SimpleStation* elem2;
        while ((elem1 = it1.moveToNext()) != nullptr && (elem2 = it2.moveToNext()) != nullptr)
        {
            REQUIRE(elem1 == elem2);
        }
        REQUIRE(it1.moveToNext() == nullptr);
        REQUIRE(it2.moveToNext() == nullptr);
    }
}