
//AUTHOR CODE: Pietro Bertipaglia

#ifndef VEHICLE_H
#define VEHICLE_H

#include <vector>
#include <string>

struct speedSegment
{
    double speed_kmh = 0;
    double duration_min = 0;
};

class  Vehicle
{
public:
    void set_vehicle(const std::string& _car_plate, const int& _entry_svincolo, const int& _exit_svincolo, const double& _start_time, const std::vector<speedSegment>& sp);
    const std::string& get_car_plate() const;
    const int& get_entry_svincolo() const;
    const int& get_exit_svincolo() const;
    const double& get_start_time() const;
    const std::vector<speedSegment>& get_speed_segments() const;

private:
    std::string car_plate = "";
    int entry_svincolo = 0;
    int exit_svincolo = 0;
    double start_time = 0.0;

    std::vector<speedSegment> profile;
};

#endif
