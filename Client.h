#ifndef CLIENT_H
#define CLIENT_H

#include "Comanda.h"
#include <ostream>
#include <istream>

class Client: public Comanda {
private:
    char nume[60];  // Numele clientului
    Comanda comanda; //comanda clientului

public:
    // TODO: de implementat
    Client() = default;
    Client(const char* nume, const Comanda& comanda);
    Client(const Client& c);

    char* getNume();
    Comanda getComanda();

    void setNume(const char* nume);
    void setComanda(const Comanda& comanda);

    friend std::ostream& operator<<(std::ostream& out, const Client& c);

    Client& operator=(const Client& c);
};

#endif
