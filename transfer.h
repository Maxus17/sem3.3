#ifndef TRANSFER_H
#define TRANSFER_H

#include "simple.h"
#include<vector>

namespace Station
{
    /// Transfer station class that inherits from SimpleStation
    /// Represents a station where passengers can transfer between different lines
    class TransferStation : public SimpleStation
    {
        std::vector<std::string> transfer_lines;  ///< List of transfer line names available at this station

    public:
        /// Constructor for creating a new transfer station with a name
        /// @param new_name Name of the transfer station
        explicit TransferStation(const std::string& new_name);

        /// Constructor for converting a SimpleStation to a TranserStation
        /// @param station Existing SimpleStation object to convert
        explicit TransferStation(const SimpleStation& station);

        /// Default station destructor
        ~TransferStation() override = default;

        /// Get the list of transfer lines available at this station
        /// @return Vector containing names of all transfer lines
        [[nodiscard]] std::vector<std::string>& getTransferLines();

        /// Get the constant list of transfer lines available at this station (read-only version)
        /// @return Const reference of transfer lines available at this station
        [[nodiscard]] const std::vector<std::string>& getTransferLines() const;

        /// Print detailed information about the transfer station
        /// @param out Output stream where information will be printed
        void printInfo(std::ostream& out) override;

        /// Get the type of this station
        /// @return TRANSFER enum value
        StationType getType() const override;

        /// Add a new transfer line to the station
        /// @param line Name of the transfer line to add
        /// @note Duplicate line names are not added (checked internally)
        void addTransferLine(const std::string& line);
    };
}

#endif