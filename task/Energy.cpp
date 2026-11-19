#include "Energy.hpp"
#include "Errors.hpp"
EnergyConsumer::EnergyConsumer(double energy_user) : energy(energy_user) {
    if (energy < 0) {
        throw DataError("< 0");
    }
}