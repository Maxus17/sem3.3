#ifndef SIMPLE_H
#define SIMPLE_H

#include<string>

namespace Station
{
    /// Types of stations in the transportation system
    enum StationType
    {
        SIMPLE,    ///< Simple station
        TRANSFER,  ///< Transfer station
        HUB        ///< Hub/central station
    };

    /// Base class representing a station in the transportation system
    /// Contains basic station information and provides core functionality
    class SimpleStation
    {
    protected:
        std::string name;  ///< Station name

    public:
        /// Station constructor
        /// @param new_name Station name (cannot be empty)
        explicit SimpleStation(const std::string& new_name);

        /// Default station destructor
        virtual ~SimpleStation() = default;

        /// Get the station name
        /// @return Current station name
        [[nodiscard]] std::string getName() const;

        /// Set a new name for the station
        /// @param new_name New station name (cannot be empty)
        /// @throws std::invalid_argument if new_name is empty
        void setName(const std::string new_name);

        /// Print station information to the output stream
        /// @param out Output stream where information will be printed
        virtual void printInfo(std::ostream& out);

        /// Get the type of the station
        /// @return StationType enum value representing the station type
        virtual StationType getType() const;

        /// Less-than comparison operator for SimpleStation objects
        /// Compares stations based on their names using lexicographical ordering
        /// @param other The other SimpleStation object to compare against
        /// @return true if this station's name comes before the other station's name alphabetically,
        ///         false otherwise
        /// @note This operator enables stations to be sorted in containers like std::set or std::map,
        /// and is used by Table<T> for maintaining sorted order
        bool operator<(const SimpleStation& other) const;

        /// Template method to change the station type
        /// Converts a SimpleStation object to a derived class type T
        /// @tparam T Target type (must inherit from SimpleStation)
        /// @param station Station object to convert
        /// @return New object of type T constructed from the station
        /// @note Uses static_assert to ensure T is derived from SimpleStation
        template<typename T>
        static  T changeType(const SimpleStation& station)
        {
            static_assert(std::is_base_of<SimpleStation, T>::value, "T must be the heir of simple station");

            return T(station);
        }

    };
}

#endif