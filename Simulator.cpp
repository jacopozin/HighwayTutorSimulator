
//AUTHOR CODE: Pietro Bertipaglia

#include "Simulator.h"
#include <random>

Simulator::Simulator(int vehicles_quantity, int svincoli_quanity, const std::vector<Svincolo>& svincoli_vector, bool debug_mode)
{
    if (vehicles_quantity > 0)
        vehicles.resize(vehicles_quantity);
    else
        throw std::invalid_argument("quantity of vehicles is invalid!");

    //in case in future the car plate changes
    const int number_of_letters_in_plate = 4;
    const int number_of_numbers_in_plate = 3;
    int result{26};
    if (number_of_letters_in_plate > 0)
    {
        if (number_of_letters_in_plate > 1)
        {
            for (int i = 2; i <= number_of_letters_in_plate; i++)
                result *= 26; //26 cause there could be letters from A to Z, so 26
        }
    }
    else
        throw std::invalid_argument("number of letters in car plate is invalid!");

    if (number_of_numbers_in_plate > 0)
    {
        for (int i = 1; i <= number_of_numbers_in_plate; i ++)
            result *= 10; //10 cause the possible numbers are 0 to 9, so 10
    }
    else
        throw std::invalid_argument("number of numbers in car plate is invalid!");
    const int MAX = result;


    //---


    //
    std::random_device random_device;
    std::mt19937 gen(random_device());
    //to generate deterministic values (so we can be sure to not have duplicates)
    const int a = 31001147; //31 * 1000037
    std::uniform_int_distribution<> offset(INT_MAX / 2, INT_MAX);
    const int b = offset(gen);


    //---


    //auxiliar variaibles, for containing temporary values and to contain the alphabet
    //this for the car plate
    const std::string letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int index{};
    int l4{};
    int l3{};
    int n{};
    int l2{};
    int l1{};
    //for the entry svincolo and exit svincolo
    int entry{};
    int exit{};
    if (svincoli_quanity < 2)
    {
        throw std::invalid_argument("quantity of svincoli is invalid!");
    }
    if (svincoli_quanity == 2)
    {
        entry = 0;
        exit = 1;
    }
    std::uniform_int_distribution<> random_entry(0, svincoli_quanity - 2);
    //-1 to stay within the array, another -1 cause if the car enter has to exit so
    //it cant enter at the last entryand then disapear
    
    //time entering in the highway
    double time{};

    //actual generate the vehicles
    for (int i = 0; i < vehicles.size(); i ++)
    {
        //car plate
        std::string result = "";
        
        index = (static_cast<long long>(a) * i + b) % MAX;
        l4 = index % 26; index /= 26;
        l3 = index % 26; index /= 26;
        n = index % 1000; index /= 1000;
        l2 = index % 26; index /= 26;
        l1 = index % 26; index /= 26;
        
        result += letters[l1];
        result += letters[l2];
        if (n < 1000)
        {
            if (n < 100)
            {
                if (n < 10)
                    result += "00" + std::to_string(n);
                else
                    result += "0" + std::to_string(n);
            }
            else
                result += std::to_string(n);
        }
        result += letters[l3];
        result += letters[l4];


        // ---


        //entry and exit
        if (svincoli_quanity > 2)
        {
            entry = random_entry(gen);
            std::uniform_int_distribution<> random_exit(entry + 1, svincoli_quanity - 1);
            exit = random_exit(gen);
        }

        //creating speed profile
        double distnace = svincoli_vector[exit].km - svincoli_vector[entry].km;

        std::uniform_real_distribution<double> random_velocity_speed_profile(80, 190);
        std::uniform_real_distribution<double> random_time_speed_profile(5, 15);

        std::vector<speedSegment> speed_profile_to_add;

        while (distnace > 0)
        {
            double velocity_i = random_velocity_speed_profile(gen);
            double time_i = random_time_speed_profile(gen);

            double space_done= velocity_i * (time_i / 60.0);
            distnace -= space_done;

            speedSegment speed_segment{};
            speed_segment.speed_kmh = velocity_i;
            speed_segment.duration_min = time_i;

            speed_profile_to_add.push_back(speed_segment);
        }


        // ---


        //saving the result
        vehicles[i].set_vehicle(result, entry, exit, time, speed_profile_to_add);

        //debug only
        if (debug_mode)
        {
            std::cout << "PLATE: " << result << ", " << "ENTRY: " << entry << ", " << "EXIT: " << exit << ", " << "TIME: " << time << std::endl;
            std::cout << "SPEED PROFILE:" << std::endl;
            for (auto s : vehicles[i].get_speed_segments())
            {
                std::cout << "      VELOCITY: " << s.speed_kmh << "," << "TIME: " << s.duration_min << std::endl;
            }

            std::cout << std::endl;
        }
            

        //updating the time
        std::uniform_real_distribution<double> random_time_update(0.5, 10.0);
        time += random_time_update(gen);
    }
}

void Simulator::GenerateFileRuns()
{
    std::ofstream outFile("Data/Runs.txt");
    if (!outFile.is_open()) {
        std::cerr << "Error occured in the creation of the file Runs.txt" << std::endl;
        return;
    }

    for (const auto& v : vehicles)
    {
        outFile << v.get_car_plate() << " "
            << v.get_entry_svincolo() << " "
            << v.get_exit_svincolo() << " "
            << v.get_start_time() << " ";

        const auto& s_s = v.get_speed_segments();
        for (size_t i = 0; i < s_s.size(); i++) {
            outFile << s_s[i].speed_kmh << " " << s_s[i].duration_min;
            if (i != s_s.size() - 1)
                outFile << ", ";
        }
        outFile << std::endl;
    }
}

void Simulator::GenerateFilePassages(const std::vector<Varco>& vector_varchi, const std::vector<Svincolo>& vector_svincoli)
{
    std::ofstream outFile("Data/Passages.txt");
    if (!outFile.is_open()) {
        std::cerr << "Error occured in the creation of the file Runs.txt" << std::endl;
        return;
    }

    for (int i = 0; i < vehicles.size(); i ++)
    {
        int index_varco_start{ -1 };
        int index_varco_end{ -1 };
        bool found_start{ false };
        for (int n = 0; n < vector_varchi.size(); n ++)
        {
            //finds the varco after the entry svincolo
            if (vector_varchi[n].km >= vector_svincoli[vehicles[i].get_entry_svincolo()].km && !found_start)
            {
                index_varco_start = n;
                found_start = true;
            }

            //finds the varco before the exit svincolo
            if (vector_varchi[n].km <= vector_svincoli[vehicles[i].get_exit_svincolo()].km)
            {
                index_varco_end = n;
            }
        }

        //...

        if (index_varco_start == -1 || index_varco_end == -1 || index_varco_start > index_varco_end)
        {
            continue;
        }

        const std::vector<speedSegment>& profile = vehicles[i].get_speed_segments();
        double distance_covered = vector_svincoli[vehicles[i].get_entry_svincolo()].km; //starting at the first varco
        double current_time = vehicles[i].get_start_time(); //time of entry in seconds

        int next_varco_index = index_varco_start;

        for (const auto& s_s : profile)
        {
            double segment_distance = s_s.speed_kmh * (s_s.duration_min / 60.0); //km done in this segment

            //checking the varchi that are in this segment of space
            while (next_varco_index <= index_varco_end && vector_varchi[next_varco_index].km <= distance_covered + segment_distance)
            {
                double remaining_distance = vector_varchi[next_varco_index].km - distance_covered;
                double time_to_varco = remaining_distance / s_s.speed_kmh * 3600.0;
                double passage_time = current_time + time_to_varco;

                outFile << vector_varchi[next_varco_index].id << " "
                    << vehicles[i].get_car_plate() << " "
                    << passage_time << std::endl;

                next_varco_index++;
            }

            //updating the distance and time
            distance_covered += segment_distance;
            current_time += s_s.duration_min * 60.0;

            if (next_varco_index > index_varco_end)
                break;
        }
    }
}
