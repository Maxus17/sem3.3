#ifndef METROLINE_H
#define METROLINE_H

#include "simple.h"
#include "table.h"

using namespace Station;

namespace MetroApp
{
    /// Represents a metro line in the transportation system
    /// Contains a collection of stations along the line in sorted order
    class MetroLine
    {
        std::string name;                        ///< Name of the metro line
        Table<SimpleStation> table_of_stations;  ///< Table storing stations on this line (sorted by name)

    public:

        /// Default constructor for creating a new metro line
        MetroLine() = default;

        /// Constructor for creating a new metro line
        /// @param new_name Name of the metro line
        explicit MetroLine(const std::string& new_name);

        /// Get the name of the metro line
        /// @return Current name of the line
        [[nodiscard]] std::string getName() const;

        /// Get a copy of the table of stations (mutable version)
        /// Allows modification of the station table
        /// @return Copy of the Table of SimpleStation objects
        [[nodiscard]] Table<SimpleStation> getTableCopy();

        /// Get a reference to the table of stations (mutable version)
        /// Allows modification of the station table
        /// @return Reference to the Table of SimpleStation objects
        [[nodiscard]] Table<SimpleStation>& getTableOfStations();

        /// Get a const reference to the table of stations (read-only version)
        /// Provides read-only access to the station table
        /// @return Const reference to the Table of SimpleStation objects
        [[nodiscard]] const Table<SimpleStation>& getTableOfStations() const;

        /// Set a new name for the metro line
        /// @param line_name New name for the line
        void setName(const std::string& line_name);

        /// Add a station to this metro line
        /// The station is inserted into the table in sorted order by name
        /// @param station Pointer to the station to add (line takes ownership)
        void addStation(SimpleStation* station);

        /// View all stations on this line
        /// Outputs information about each station to the specified stream
        /// @param out Output stream for displaying station information
        void viewStations(std::ostream& out);
    };
}

#endif 