
//AUTHOR CODE: Pietro Bertipaglia

#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <vector>
#include <iostream>
#include "Vehicle.h"
#include "Highway.h"
#include <stdexcept>
#include <fstream>

class Simulator
{
public:
    Simulator(int vehicles_quantity, int svincoli_quanity, const std::vector<Svincolo>& svincoli_vector, bool debug_mode);
    //~Simulator();

    void GenerateFileRuns();
    void GenerateFilePassages(const std::vector<Varco>& vector_varchi, const std::vector<Svincolo>& vector_svincoli);

private:
    std::vector<Vehicle> vehicles;
};

#endif

//NOTE: to mantain a the generation of vehicles that is low in term of time complexity i decied to
//utilize a pseudo-random generation for the vehicles, so this way it still seems a random generation so
//the simulator can work normaly and the time used to make the simulation doesnt explode, this was decied after
//thinking about the fact that if we generate a low number of vehicles in a random way its unlikely to
//generate two or more times the same car plate and even if it would happen it could be possible to all the generated ones
//and if it was indeed already generated it generate another one, the problem is that if we geerate a large amout of vehicles
//and for large i mean that is very close to the max number of car plate combination, its not efficient to
//regenerate every time we have a car plate that already exits, so due to the fact that the simulator is to
//validate the code i decided to make it pseudo-random.
//i also decied to proceed in this way cause i love to over engeneer things.
