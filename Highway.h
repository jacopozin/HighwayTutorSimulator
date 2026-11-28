
// Autore codice: Jacopo Zin

#ifndef HIGHWAY_H
#define HIGHWAY_H

#include <vector>
#include <string>

/*
 * Struttura che rappresenta un varco autostradale.
 * Ogni varco è identificato da:
 *  - un ID assegnato automaticamente
 *  - una distanza dall'origine (in km)
 */
struct Varco {
    int id;
    double km;
};

/*
 * Struttura che rappresenta uno svincolo (ingresso/uscita).
 * Anche in questo caso l'ID è assegnato automaticamente
 * in base all'ordine di distanza.
 */
struct Svincolo {
    int id;
    double km;
};

/*
 * Classe che crea l'autostrada come insieme di varchi e svincoli.
 * Si occupa della lettura da file e della validazione dei dati.
 */
class Highway {
private:
    // Vettori di varchi e di svincoli
    std::vector<Varco> varchi;
    std::vector<Svincolo> svincoli;

    // Metodo che verifica il rispetto dei vincoli richiesti
    void validate() const;

public:
    // Metodo che legge il file dato in ingresso e ne valida la scrittura
    void loadFromFile(const std::string& filename);

    // Metodi di accesso in sola lettura
    const std::vector<Varco>& getVarchi() const;
    const std::vector<Svincolo>& getSvincoli() const;
};

#endif
