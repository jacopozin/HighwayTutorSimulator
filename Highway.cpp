
// Autore codice: Jacopo Zin

#include "Highway.h"

#include <fstream>
#include <algorithm>
#include <cmath>
#include <stdexcept>

/*
 * Metodo per il caricamento dell'autostrada da file.
 * Si occupa di:
 *  - leggere i dati
 *  - separare varchi e svincoli
 *  - ordinare per distanza
 *  - assegnare gli ID
 *  - verificare i vincoli
 */
void Highway::loadFromFile(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file) {
        throw std::runtime_error("Errore apertura file Highway.txt");
    }

    // Pulizia delle strutture dati nel caso di ricaricamento
    varchi.clear();
    svincoli.clear();

    double km;
    char type;

    // Lettura riga per riga del file
    while (file >> km >> type) {
        if (type == 'V') {
            Varco v;
            v.km = km;
            varchi.push_back(v);
        }
        else if (type == 'S') {
            Svincolo s;
            s.km = km;
            svincoli.push_back(s);
        }
        else {
            // Tipo non riconosciuto: input non valido
            throw std::runtime_error("Tipo non valido nel file (atteso V o S)");
        }
    }

    // Ordinamento dei varchi e degli svincoli in base alla distanza
    std::sort(varchi.begin(), varchi.end(),
        [](const Varco& a, const Varco& b) {
            return a.km < b.km;
        });

    std::sort(svincoli.begin(), svincoli.end(),
        [](const Svincolo& a, const Svincolo& b) {
            return a.km < b.km;
        });

    // Assegnazione degli ID in ordine crescente
    for (size_t i = 0; i < varchi.size(); ++i) {
        varchi[i].id = static_cast<int>(i + 1);
    }

    for (size_t i = 0; i < svincoli.size(); ++i) {
        svincoli[i].id = static_cast<int>(i + 1);
    }

    // Verifica finale dei vincoli richiesti dal progetto
    validate();
}

/*
 * Controlla che la configurazione dell'autostrada sia valida.
 * In caso contrario viene sollevata un'eccezione.
 */
void Highway::validate() const {
    // Deve esserci almeno una coppia di varchi
    if (varchi.size() < 2) {
        throw std::runtime_error("Numero insufficiente di varchi");
    }

    // Controllo presenza svincoli prima del primo varco e dopo l'ultimo
    bool beforeFirst = false;
    bool afterLast = false;

    for (const auto& s : svincoli) {
        if (s.km < varchi.front().km)
            beforeFirst = true;
        if (s.km > varchi.back().km)
            afterLast = true;
    }

    if (!beforeFirst || !afterLast) {
        throw std::runtime_error("Svincoli iniziali o finali mancanti");
    }

    // Controllo distanza minima di 1 km tra ogni varco e ogni svincolo
    for (const auto& v : varchi) {
        for (const auto& s : svincoli) {
            if (std::fabs(v.km - s.km) < 1.0) {
                throw std::runtime_error("Svincolo troppo vicino a un varco");
            }
        }
    }
}

// Restituisce la lista dei varchi (sola lettura)
const std::vector<Varco>& Highway::getVarchi() const {
    return varchi;
}

// Restituisce la lista degli svincoli (sola lettura)
const std::vector<Svincolo>& Highway::getSvincoli() const {
    return svincoli;
}
