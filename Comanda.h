#ifndef COMANDA_H
#define COMANDA_H

#include "Produs.h"

class Comanda {
protected:
    int id;
    int zi, luna, an;             // Data comenzii
    int nrProduse;                // Numarul total de produse din comanda
    Produs* produse;              // Vector alocat dinamic pentru produsele din comanda

public:

    // TODO: de implementat
};

#endif
