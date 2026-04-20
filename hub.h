#ifndef HUB_H
#define HUB_H

#include "transfer.h"

namespace Station
{
    /// Hub station class that inherits from SimpleStation
    /// Represents a major transportation hub with complex transfer connections
    /// Stores transfer information as station-line pairs
    class Hub : public SimpleStation
    {
        std::vector<std::pair<std::string, std::string>> transfers;  ///< List of transfer connections as (station_name, line_name) pairs

    public:
        /// Constructor for creating a new hub station with a name
        /// @param new_name Name of the hub station
        explicit Hub(const std::string& new_name);

        /// Constructor for converting a SimpleStation to a Hub
        /// @param station Existing SimpleStation object to convert
        explicit Hub(const SimpleStation& station);

        /// Default hub destructor
        ~Hub() override = default;

        /// Get a mutable reference to all transfer connections at this hub
        /// Allows direct modification of the transfer list (adding, removing, or changing transfers)
        /// @return Reference to the vector of transfer connections as (station_name, line_name) pairs
        /// @warning Modifying the returned vector directly bypasses any validation logic
        /// that might be implemented in addTransfer() method
        [[nodiscard]] std::vector<std::pair<std::string, std::string>>& getTransfers();

        /// Get a read-only reference to all transfer connections at this hub
        /// Provides const-correct access to the transfer list without allowing modifications
        /// @return Const reference to the vector of transfer connections as (station_name, line_name) pairs
        /// @note This is the preferred method for accessing transfers when only reading is needed
        [[nodiscard]] const std::vector<std::pair<std::string, std::string>>& getTransfers() const;

        /// Print detailed information about the hub station including all transfer connections
        /// @param out Output stream where information will be printed
        void printInfo(std::ostream& out) override;

        /// Get the type of this station
        /// @return HUB enum value
        StationType getType() const override;

        /// Add a new transfer connection to the hub
        /// @param station Name of the connecting station
        /// @param line Name of the line for the transfer
        void addTransfer(const std::string& station, const std::string& line);
    };
}

#endif
