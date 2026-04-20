#ifndef TABLE_H
#define TABLE_H

#include "iterator.h"
#include<iostream>
#include<string>
#include <algorithm>
#include <concepts>

template<typename T>
concept Comparable = requires(const T a, const T b) {
    { a < b } -> std::convertible_to<bool>;
};

/// Generic sorted table container for storing pointers to objects
/// Maintains elements in sorted order by name and provides efficient lookup
/// @tparam T Type of elements stored in the table (must have getName() method)
template<typename T>
    requires Comparable<T>
class Table
{
    T** table = nullptr;          ///< Dynamic array of pointers to T objects
    size_t filled = 0;            ///< Number of currently stored elements
    size_t size = 0;              ///< Current capacity of the table (total allocated slots)

public:
    /// Default constructor
    Table() = default;

    /// Copy constructor
    /// Creates a deep copy of another Table object
    /// @param other Table to copy from
    Table(const Table& other) : filled(other.filled), size(other.size)
    {
        if (size > 0)
        {
            table = new T * [size];
            std::copy(other.table, other.table + other.filled, table);
        }
        else
        {
            table = nullptr;
        }
    }

    /// Destructor
    /// Frees all dynamically allocated memory including stored objects
    ~Table()
    {
        for (size_t i = 0; i < filled; i++)
        {
            delete table[i];
        }

        delete[] table;
    }

    /// Copy assignment operator
    /// Performs deep copy assignment from another Table
    /// @param other Table to copy from
    /// @return Reference to this Table
    Table& operator=(const Table& other)
    {
        if (this == &other) return *this;

        for (size_t i = 0; i < filled; i++) {
            delete table[i];
        }
        delete[] table;

        filled = other.filled;
        size = other.size;

        if (size > 0) {
            table = new T * [size];
            for (size_t i = 0; i < filled; i++) {
                table[i] = new T(*other.table[i]); 
            }
        }
        else {
            table = nullptr;
        }

        return *this;
    }

    /// Find the index of an element by its name
    /// Uses binary search for efficient lookup (O(log n))
    /// @param name Name of the element to find
    /// @return Index of the element in the table
    /// @throws std::invalid_argument if element with given name is not found
    size_t findElement(const std::string& name)
    {
        auto pos = std::lower_bound(table, table + filled, name,
            [](const T* elem, const std::string& name)
            {
                return elem->getName() < name;
            });

        if (pos == table + filled || (*pos)->getName() != name)
        {
            throw std::invalid_argument("Element not found in table: " + name);
        }

        return static_cast<size_t>(pos - table);
    }

    /// Add a new element to the table
    /// Maintains sorted order by element name
    /// Automatically resizes the table if capacity is reached
    /// @param element Pointer to the element to add (table takes ownership)
    void addElement(T* element)
    {
        if (filled == size)
        {
            size_t new_size;
            if (size == 0) {
                new_size = 1;
            }
            else {
                new_size = size * 2;
            }
            T** new_table = new T * [new_size];

            std::move(table, table + filled, new_table);
            delete[] table;

            table = new_table;
            size = new_size;
        }

        auto position = std::lower_bound(table, table + filled, element,
            [](const T* a, const T* b)
            {
                return *a < *b;
            });

        std::rotate(position, table + filled, table + filled + 1);

        *position = element;
        ++filled;
    }

    /// Delete an element from the table by name
    /// Frees the memory of the deleted element and maintains sorted order
    /// @param name Name of the element to delete
    /// @throws std::invalid_argument if element with given name is not found
    void deleteElement(const std::string& name)
    {
        size_t id = findElement(name);

        delete table[id];

        --filled;

        for (size_t i = id; i < filled; ++i) 
        {
            table[i] = table[i + 1];
        }
    }

    /// Get an element by its index
    /// @param id Index of the element to retrieve
    /// @return Pointer to the element at the specified index
    /// @throws std::out_of_range if index is out of bounds
    T* getElement(size_t id)
    {
        if (id >= filled) throw std::out_of_range("Index out of range");

        return table[id];
    }

    /// Get an iterator pointing to the first element in the table
    /// Creates and returns an Iterator positioned at the beginning of the table
    /// @return Iterator object ready to iterate from the first element
    /// @note This method enables range-based for loops on Table objects:
    /// for (auto* element : table) { ... }
    Iterator<T> begin()
    {
        return Iterator<T>(table, filled);
    }

    /// Get an constant iterator pointing to the first element in the table
    /// Creates and returns an Iterator positioned at the beginning of the table
    /// @return Constant iterator object ready to iterate from the first element
    /// @note This method enables range-based for loops on Table objects:
    /// for (auto* element : table) { ... }
    Iterator<T> end() 
    {
        return Iterator<T>(table + filled, 0);
    }

    /// Get an iterator pointing past the last element in the table
    /// Creates and returns an Iterator representing the end position
    /// @return Iterator object representing the end of iteration
    /// @note The returned iterator has size=0 and table_ptr pointing to table+filled,
    /// so next() will always return nullptr
    const Iterator<T> begin() const
    {
        return Iterator<T>(const_cast<T**>(table), filled);
    }

    /// Get an constant iterator pointing past the last element in the table
    /// Creates and returns an Iterator representing the end position
    /// @return Constant iterator object representing the end of iteration
    /// @note The returned iterator has size=0 and table_ptr pointing to table+filled,
    /// so next() will always return nullptr
    const Iterator<T> end() const 
    {
        return Iterator<T>(const_cast<T**>(table + filled), 0);
    }

    /// Get the number of elements currently stored in the table
    /// @return Number of filled positions
    size_t getFilled() const
    {
        return filled;
    }

    /// Get the current capacity of the table
    /// @return Total allocated size (including empty slots)
    size_t getSize() const
    {
        return size;
    }
};

#endif