#ifndef COMANDA_H
#define COMANDA_H

#include "Produs.h"
#include <ostream>
#include <istream>

class Comanda
{
protected:
    int id = -2;                  // id default
    int zi = 0, luna = 0, an = 0; // Data comenzii
    int nrProduse = 0;            // Numarul total de produse din comanda
    Produs *produse = NULL;       // Vector alocat dinamic pentru produsele din comanda

public:
    // TODO: de implementat
    Comanda() = default;
    Comanda(int id, int zi, int luna, int an, int nrProduse);
    Comanda(const Comanda &c);

    int getId();
    int getZi();
    int getLuna();
    int getAn();
    int getNrProduse();
    Produs *getProduse();
    Produs &getProdus(int index);

    void setProdus(int index, const char *denumire, float pret, int cantitate);
    void setId(const int id);
    void setZi(const int zi);
    void setLuna(const int luna);
    void setAn(const int an);
    void setNrProduse(const int nrProduse);
    void setProduse(Produs *produse);

    Comanda &operator=(const Comanda &c);

    friend std::ostream &operator<<(std::ostream &out, const Comanda &c);

    void afiseazaStocRamas(std::ostream &out);
    const char *gasesteProdusDupaNume();

    ~Comanda();
};

#endif
