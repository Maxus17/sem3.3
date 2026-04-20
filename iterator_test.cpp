#define _CRTDBG_MAP_ALLOC
#include <cstdlib>
#include <crtdbg.h>

#ifdef _DEBUG
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DBG_NEW
#endif

#include "simple.h"
#include "iterator.h"
#include <catch2/catch_test_macros.hpp>
#include <random>
#include <ctime>

using namespace Station;

TEST_CASE("Iterator basic functionality")
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int element_count = std::rand() % 100 + 1;

    SECTION("Default constructor")
    {
        Iterator<SimpleStation> iter;
        REQUIRE(iter.moveToNext() == nullptr);
    }

    SECTION("Attach method")
    {
        SimpleStation** array = new SimpleStation * [element_count];
        for (int i = 0; i < element_count; i++)
        {
            array[i] = new SimpleStation("Station_" + std::to_string(i));
        }

        Iterator<SimpleStation> iter;
        iter.attach(array, element_count);

        for (int i = 0; i < element_count; i++)
        {
            SimpleStation* station = iter.moveToNext();
            REQUIRE(station != nullptr);
        }

        for (int i = 0; i < element_count; i++)
        {
            delete array[i];
        }
        delete[] array;
    }

    SECTION("moveToNext method")
    {
        SimpleStation** array = new SimpleStation * [element_count];
        for (int i = 0; i < element_count; i++)
        {
            array[i] = new SimpleStation("Station_" + std::to_string(i));
        }

        Iterator<SimpleStation> iter;
        iter.attach(array, element_count);

        for (int i = 0; i < element_count; i++)
        {
            SimpleStation* station = iter.moveToNext();
            REQUIRE(station != nullptr);
            REQUIRE(station->getName() == "Station_" + std::to_string(i));
        }
        REQUIRE(iter.moveToNext() == nullptr);

        for (int i = 0; i < element_count; i++)
        {
            delete array[i];
        }
        delete[] array;
    }

    SECTION("Operator* dereference")
    {
        SimpleStation** array = new SimpleStation * [element_count];
        for (int i = 0; i < element_count; i++)
        {
            array[i] = new SimpleStation("Stat_" + std::to_string(i));
        }

        Iterator<SimpleStation> iter(array, element_count);

        for (int i = 0; i < element_count; i++)
        {
            SimpleStation* station = *iter;
            REQUIRE(station != nullptr);
            REQUIRE(station->getName() == "Stat_" + std::to_string(i));
            ++iter;
        }

        for (int i = 0; i < element_count; i++)
        {
            delete array[i];
        }
        delete[] array;
    }

    SECTION("Prefix increment operator++")
    {
        SimpleStation** array = new SimpleStation * [3];
        array[0] = new SimpleStation("A");
        array[1] = new SimpleStation("B");
        array[2] = new SimpleStation("C");

        Iterator<SimpleStation> iter(array, 3);

        REQUIRE((*iter)->getName() == "A");
        ++iter;
        REQUIRE((*iter)->getName() == "B");
        ++iter;
        REQUIRE((*iter)->getName() == "C");
        ++iter;

        for (int i = 0; i < 3; i++)
        {
            delete array[i];
        }
        delete[] array;
    }

    SECTION("Postfix increment operator++(int)")
    {
        SimpleStation** array = new SimpleStation * [3];
        array[0] = new SimpleStation("A");
        array[1] = new SimpleStation("B");
        array[2] = new SimpleStation("C");

        Iterator<SimpleStation> iter(array, 3);

        Iterator<SimpleStation> old = iter++;
        REQUIRE((*old)->getName() == "A");
        REQUIRE((*iter)->getName() == "B");

        old = iter++;
        REQUIRE((*old)->getName() == "B");
        REQUIRE((*iter)->getName() == "C");

        for (int i = 0; i < 3; i++)
        {
            delete array[i];
        }
        delete[] array;
    }

    SECTION("Equality operator==")
    {
        SimpleStation** array = new SimpleStation * [element_count];
        for (int i = 0; i < element_count; i++)
        {
            array[i] = new SimpleStation("Station_" + std::to_string(i));
        }

        Iterator<SimpleStation> iter1(array, element_count);
        Iterator<SimpleStation> iter2(array, element_count);
        Iterator<SimpleStation> iter3(nullptr, 0);

        REQUIRE(iter1 == iter2);
        REQUIRE_FALSE(iter1 == iter3);

        ++iter1;
        REQUIRE_FALSE(iter1 == iter2);

        for (int i = 0; i < element_count; i++)
        {
            delete array[i];
        }
        delete[] array;
    }

    SECTION("Inequality operator!=")
    {
        SimpleStation** array = new SimpleStation * [element_count];
        for (int i = 0; i < element_count; i++)
        {
            array[i] = new SimpleStation("Station_" + std::to_string(i));
        }

        Iterator<SimpleStation> iter1(array, element_count);
        Iterator<SimpleStation> iter2(array, element_count);
        Iterator<SimpleStation> iter3(nullptr, 0);

        REQUIRE_FALSE(iter1 != iter2);
        REQUIRE(iter1 != iter3);

        ++iter1;
        REQUIRE(iter1 != iter2);

        for (int i = 0; i < element_count; i++)
        {
            delete array[i];
        }
        delete[] array;
    }

    SECTION("Constructor with parameters")
    {
        SimpleStation** array = new SimpleStation * [element_count];
        for (int i = 0; i < element_count; i++)
        {
            array[i] = new SimpleStation("Station_" + std::to_string(i));
        }

        Iterator<SimpleStation> iter(array, element_count);

        for (int i = 0; i < element_count; i++)
        {
            SimpleStation* station = *iter;
            REQUIRE(station != nullptr);
            ++iter;
        }

        for (int i = 0; i < element_count; i++)
        {
            delete array[i];
        }
        delete[] array;
    }
}