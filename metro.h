#ifndef METRO_H
#define METRO_H

#include "line.h"
#include<vector>

namespace MetroApp
{
    /// Main class representing the entire metro system
    /// Manages multiple metro lines and provides system-wide operations
    class Metro {
    private:
        std::vector<MetroLine*> lines;  ///< Collection of all metro lines in the system

    public:
        /// Default constructor
        Metro() = default;

        /// Destructor
        /// Frees all dynamically allocated metro lines
        ~Metro();

        /// Get all metro lines in the system
        /// @return Vector of pointers to MetroLine objects (read-only access)
        [[nodiscard]] std::vector<MetroLine*>& getLines();

        /// Add a new metro line to the system
        /// @param line Pointer to the MetroLine to add (Metro takes ownership)
        void addLine(MetroLine* line);

        /// Find a station by name across all metro lines
        /// Searches through all lines to locate a station with the given name
        /// @param station_name Name of the station to find
        /// @param found_line Reference to store pointer to the line where station was found
        /// @return Pointer to the found station, or nullptr if not found
        SimpleStation* findStation(const std::string& station_name, MetroLine*& found_line);

        /// Delete a metro line from the system by name
        /// Removes the line and frees its memory
        /// @param line_name Name of the line to delete
        void deleteLine(const std::string& line_name);  

        void deleteStation(const std::string& line_name, const std::string& station_name);
    };
}

#endif