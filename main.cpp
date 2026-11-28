
// Autore codice: Jacopo Zin

#include "Simulator.h"
#include "Highway.h"
#include <iostream>

/*
 * Programma di test per il caricamento e la stampa
 * della struttura dell'autostrada.
 */
int main() {
    Highway highway{};

    try {
        // Caricamento del file di configurazione
        highway.loadFromFile("Data/Highway.txt");

        // Stampa dei varchi
        std::cout << "VARCHI\n";
        for (const auto& v : highway.getVarchi()) {
            std::cout << v.id << "  " << v.km << "\n";
        }

        // Stampa degli svincoli
        std::cout << "\nSVINCOLI\n";
        for (const auto& s : highway.getSvincoli()) {
            std::cout << s.id << "  " << s.km << "\n";
        }


        // ---


        //START AUTHOR: Pietro Bertipaglia

        std::cout << std::endl;
        std::cout << "---------------" << std::endl;
        std::cout << "---------------" << std::endl;
        std::cout << "---------------" << std::endl;
        std::cout << std::endl;

        int auto_quantity = 10;
        Simulator sim(auto_quantity, static_cast<int>(highway.getSvincoli().size()), highway.getSvincoli(), true);

        sim.GenerateFileRuns();
        sim.GenerateFilePassages(highway.getVarchi(), highway.getSvincoli());

        //END AUTHOR: Pietro Bertipaglia
    }
    catch (const std::exception& e) {
        std::cerr << "Errore: " << e.what() << std::endl;
        return 1;
    }

    while (true){}

    return 0;
}
