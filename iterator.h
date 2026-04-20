
#ifndef ITERATOR_H
#define ITERATOR_H

#include <concepts>
#include <iterator>

/// Generic iterator for iterating over arrays of pointers
/// Implements a forward iterator compatible with STL algorithms and range-based for loops
/// @tparam T Type of elements pointed to by the array
template<typename T>
class Iterator
{
    size_t cur = 0;     ///< Current position in the iteration (0-based index)
    size_t size = 0;    ///< Total number of elements in the attached array
    T** table_ptr = nullptr;  ///< Pointer to the array of T* elements being iterated

public:
    /// Iterator traits required for STL compatibility
    using iterator_category = std::forward_iterator_tag;  ///< Iterator supports forward traversal
    using value_type = T*;                                 ///< Type of value returned by iterator
    using difference_type = std::ptrdiff_t;                ///< Type for distance between iterators
    using pointer = T**;                                   ///< Pointer type returned by operator->
    using reference = T*&;                                 ///< Reference type returned by operator*

    /// Default constructor
    /// Creates an invalid iterator (not attached to any array)
    Iterator() = default;

    /// Constructor from array pointer and size
    /// Creates an iterator attached to a specific array
    /// @param table Pointer to the array of T* elements
    /// @param table_size Number of elements in the array
    Iterator(T** table, size_t table_size) : table_ptr(table), size(table_size), cur(0) {
    }

    /// Get the next element in the iteration (legacy method)
    /// Moves the iterator forward and returns the element at the new position
    /// @return Pointer to the next element, or nullptr if at the end
    /// @note This is a non-STL compliant method for backward compatibility
    T* moveToNext()
    {
        if (table_ptr && cur < size)
        {
            T* element = table_ptr[cur];
            cur++;
            return element;
        }
        return nullptr;
    }

    /// Dereference operator
    /// Returns a reference to the current element in the array
    /// @return Reference to the pointer at the current position
    /// @warning Calling this on an invalid iterator or at the end causes undefined behavior
    T*& operator*()
    {
        return table_ptr[cur];
    }

    /// Dereference operator
    /// Returns a constant reference to the current element in the array
    /// @return Constant reference to the pointer at the current position
    /// @warning Calling this on an invalid iterator or at the end causes undefined behavior
    T* operator*() const
    {
        return table_ptr[cur];
    }

    /// Prefix increment operator
    /// Advances the iterator to the next position
    /// @return Reference to this iterator after incrementing
    Iterator& operator++() {
        ++cur;
        return *this;
    }

    /// Postfix increment operator
    /// Advances the iterator to the next position and returns the previous state
    /// @param int Dummy parameter to distinguish from prefix increment
    /// @return Copy of the iterator before incrementing
    Iterator operator++(int) {
        Iterator temp = *this;
        ++cur;
        return temp;
    }

    /// Equality comparison operator
    /// Two iterators are equal if they point to the same position in the same array
    /// @param other Iterator to compare with
    /// @return true if iterators are equal, false otherwise
    bool operator==(const Iterator& other) const
    {
        return cur == other.cur && table_ptr == other.table_ptr;
    }

    /// Inequality comparison operator
    /// @param other Iterator to compare with
    /// @return true if iterators are not equal, false if they are equal
    bool operator!=(const Iterator& other) const {
        return !(*this == other);
    }

    /// Attach this iterator to a new array for iteration
    /// Resets the iterator state and prepares to iterate over a different array
    /// @param table Pointer to the array of T* elements to iterate over
    /// @param table_size Number of elements in the array
    void attach(T** table, size_t table_size)
    {
        table_ptr = table;
        cur = 0;
        size = table_size;
    }
};


#endif