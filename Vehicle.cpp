
//AUTHOR CODE: Pietro Bertipaglia

#include "Vehicle.h"

void Vehicle::set_vehicle(const std::string& _car_plate, const int& _entry_svincolo, const int& _exit_svincolo, const double& _start_time, const std::vector<speedSegment>& _sp)
{
    car_plate = _car_plate;
    entry_svincolo = _entry_svincolo;
    exit_svincolo = _exit_svincolo;
    start_time = _start_time;
    profile = _sp;
}

const std::string& Vehicle::get_car_plate() const
{
    return car_plate;
}

const int& Vehicle::get_entry_svincolo() const
{
    return entry_svincolo;
}

const int& Vehicle::get_exit_svincolo() const
{
    return exit_svincolo;
}

const double& Vehicle::get_start_time() const
{
    return start_time;
}

const std::vector<speedSegment>& Vehicle::get_speed_segments() const
{
    return profile;
}
