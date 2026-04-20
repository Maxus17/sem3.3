#define _CRTDBG_MAP_ALLOC
#include <cstdlib>
#include <crtdbg.h>
#include <iostream>

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DBG_NEW
#endif

#include "table.h"
#include "simple.h"
#include <catch2/catch_test_macros.hpp>
#include <sstream>
#include <random>
#include <ctime>
#include <algorithm>

using namespace Station;

TEST_CASE("Iterator default constructor")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    Iterator<SimpleStation> iter;
    REQUIRE(iter.next() == nullptr);
}

TEST_CASE("Iterator attach method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 10 + 1;

    SECTION("Attach nullptr")
    {
        Iterator<SimpleStation> iter;
        iter.attach(nullptr);

        for (int i = 0; i < element_count; ++i)
        {
            REQUIRE(iter.next() == nullptr);
        }
    }

    SECTION("Attach empty vector")
    {
        std::vector<SimpleStation*> empty_table;
        Iterator<SimpleStation> iter;
        iter.attach(&empty_table);

        REQUIRE(iter.next() == nullptr);
    }

    SECTION("Attach and reattach")
    {
        Iterator<SimpleStation> iter;

        std::vector<SimpleStation*> table1;
        std::vector<SimpleStation> stations1;

        for (int i = 0; i < element_count; ++i)
        {
            stations1.emplace_back("Station_" + std::to_string(i));
            table1.push_back(&stations1[i]);
        }

        std::vector<SimpleStation*> table2;
        std::vector<SimpleStation> stations2;

        for (int i = 0; i < element_count; ++i)
        {
            stations2.emplace_back("New_" + std::to_string(i));
            table2.push_back(&stations2[i]);
        }

        iter.attach(&table1);
        iter.attach(&table2);

        for (int i = 0; i < element_count; ++i)
        {
            SimpleStation* station = iter.next();
            REQUIRE(station != nullptr);
            REQUIRE(station->getName() == "New_" + std::to_string(i));
        }

        REQUIRE(iter.next() == nullptr);
    }
}

TEST_CASE("Iterator next method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 10 + 1;

    SECTION("Iterate through all elements")
    {
        std::vector<SimpleStation*> table;
        std::vector<SimpleStation> stations;

        for (int i = 0; i < element_count; ++i)
        {
            stations.emplace_back("Station_" + std::to_string(i));
            table.push_back(&stations[i]);
        }

        Iterator<SimpleStation> iter;
        iter.attach(&table);

        for (int i = 0; i < element_count; ++i)
        {
            SimpleStation* station = iter.next();
            REQUIRE(station != nullptr);
            REQUIRE(station->getName() == "Station_" + std::to_string(i));
        }

        REQUIRE(iter.next() == nullptr);
    }

    SECTION("Iterate beyond end")
    {
        std::vector<SimpleStation*> table;
        std::vector<SimpleStation> stations;

        for (int i = 0; i < element_count; ++i)
        {
            stations.emplace_back("Station_" + std::to_string(i));
            table.push_back(&stations[i]);
        }

        Iterator<SimpleStation> iter;
        iter.attach(&table);

        for (int i = 0; i < element_count * 2; ++i)
        {
            SimpleStation* station = iter.next();
            if (i < element_count)
            {
                REQUIRE(station != nullptr);
            }
            else
            {
                REQUIRE(station == nullptr);
            }
        }
    }
}

TEST_CASE("Table default constructor")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    Table<SimpleStation> table;
    Iterator<SimpleStation> iter = table.getIterator();
    REQUIRE(iter.next() == nullptr);
}

TEST_CASE("Table addElement method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 10 + 1;

    SECTION("Add elements in random order")
    {
        Table<SimpleStation> table;
        std::vector<SimpleStation> stations;

        for (int i = 0; i < element_count; ++i)
        {
            stations.emplace_back("Station_" + std::to_string(std::rand() % 100));
            table.addElement(&stations[i]);
        }

        Iterator<SimpleStation> iter = table.getIterator();
        SimpleStation* prev = nullptr;
        SimpleStation* current = iter.next();

        while (current != nullptr)
        {
            if (prev != nullptr)
            {
                REQUIRE(prev->getName() <= current->getName());
            }
            prev = current;
            current = iter.next();
        }
    }

    SECTION("Add elements in sorted order")
    {
        Table<SimpleStation> table;
        std::vector<SimpleStation> stations;

        for (int i = 0; i < element_count; ++i)
        {
            stations.emplace_back("A_" + std::to_string(i));
            table.addElement(&stations[i]);
        }

        Iterator<SimpleStation> iter = table.getIterator();

        for (int i = 0; i < element_count; ++i)
        {
            SimpleStation* station = iter.next();
            REQUIRE(station != nullptr);
            REQUIRE(station->getName() == "A_" + std::to_string(i));
        }
    }

    SECTION("Add same element multiple times")
    {
        Table<SimpleStation> table;
        SimpleStation station("Test");

        for (int i = 0; i < element_count; ++i)
        {
            table.addElement(&station);
        }

        Iterator<SimpleStation> iter = table.getIterator();
        int count = 0;

        while (iter.next() != nullptr)
        {
            count++;
        }

        REQUIRE(count == element_count);
    }
}

TEST_CASE("Table findElement method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 10 + 1;

    SECTION("Find existing element")
    {
        Table<SimpleStation> table;
        std::vector<SimpleStation> stations;

        for (int i = 0; i < element_count; ++i)
        {
            stations.emplace_back("Station_" + std::to_string(i));
            table.addElement(&stations[i]);
        }

        for (int i = 0; i < element_count; ++i)
        {
            SimpleStation* found = table.findElement("Station_" + std::to_string(i));
            REQUIRE(found != nullptr);
            REQUIRE(found->getName() == "Station_" + std::to_string(i));
        }
    }

    SECTION("Find non-existing element")
    {
        Table<SimpleStation> table;
        std::vector<SimpleStation> stations;

        for (int i = 0; i < element_count; ++i)
        {
            stations.emplace_back("Station_" + std::to_string(i));
            table.addElement(&stations[i]);
        }

        REQUIRE(table.findElement("NonExisting") == nullptr);
        REQUIRE(table.findElement("") == nullptr);
    }

    SECTION("Find in empty table")
    {
        Table<SimpleStation> table;
        REQUIRE(table.findElement("Any") == nullptr);
    }
}

TEST_CASE("Table removeElement method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 10 + 1;

    SECTION("Remove existing element")
    {
        Table<SimpleStation> table;
        std::vector<SimpleStation> stations;

        for (int i = 0; i < element_count; ++i)
        {
            stations.emplace_back("Station_" + std::to_string(i));
            table.addElement(&stations[i]);
        }

        for (int i = 0; i < element_count; ++i)
        {
            table.removeElement("Station_" + std::to_string(i));
            REQUIRE(table.findElement("Station_" + std::to_string(i)) == nullptr);
        }

        Iterator<SimpleStation> iter = table.getIterator();
        REQUIRE(iter.next() == nullptr);
    }

    SECTION("Remove non-existing element")
    {
        Table<SimpleStation> table;
        std::vector<SimpleStation> stations;

        for (int i = 0; i < element_count; ++i)
        {
            stations.emplace_back("Station_" + std::to_string(i));
            table.addElement(&stations[i]);
        }

        table.removeElement("NonExisting");

        Iterator<SimpleStation> iter = table.getIterator();
        int count = 0;

        while (iter.next() != nullptr)
        {
            count++;
        }

        REQUIRE(count == element_count);
    }

    SECTION("Remove from empty table")
    {
        Table<SimpleStation> table;
        table.removeElement("Any");

        Iterator<SimpleStation> iter = table.getIterator();
        REQUIRE(iter.next() == nullptr);
    }
}

TEST_CASE("Table getIterator method")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 10 + 1;

    SECTION("Iterator from table with elements")
    {
        Table<SimpleStation> table;
        std::vector<SimpleStation> stations;

        for (int i = 0; i < element_count; ++i)
        {
            stations.emplace_back("Station_" + std::to_string(i));
            table.addElement(&stations[i]);
        }

        Iterator<SimpleStation> iter = table.getIterator();

        for (int i = 0; i < element_count; ++i)
        {
            SimpleStation* station = iter.next();
            REQUIRE(station != nullptr);
        }

        REQUIRE(iter.next() == nullptr);
    }

    SECTION("Multiple iterators from same table")
    {
        Table<SimpleStation> table;
        std::vector<SimpleStation> stations;

        for (int i = 0; i < element_count; ++i)
        {
            stations.emplace_back("Station_" + std::to_string(i));
            table.addElement(&stations[i]);
        }

        Iterator<SimpleStation> iter1 = table.getIterator();
        Iterator<SimpleStation> iter2 = table.getIterator();

        for (int i = 0; i < element_count; ++i)
        {
            SimpleStation* station1 = iter1.next();
            SimpleStation* station2 = iter2.next();
            REQUIRE(station1 != nullptr);
            REQUIRE(station2 != nullptr);
            REQUIRE(station1 == station2);
        }

        REQUIRE(iter1.next() == nullptr);
        REQUIRE(iter2.next() == nullptr);
    }
}