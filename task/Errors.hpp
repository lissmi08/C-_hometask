#include <stdexcept>
#include <string>

class FleetError : public std::runtime_error  {
    public:
        FleetError(std::string s) : std::runtime_error(s) {}
};

class InspectError : public FleetError{
    public:
        InspectError(std::string s) : FleetError(s) {}
};

class DataError : public FleetError {
    public:
        DataError(std::string s) : FleetError(s) {}
};