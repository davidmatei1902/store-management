#include "Client.h"
#include <iostream>

using namespace std;

// implementare clasa Client

Client::Client(const char *nume, const Comanda &comanda)
{
    strcpy(this->nume, nume);
    this->comanda = comanda;
}
Client::Client(const Client &c)
{
    strcpy(this->nume, c.nume);
    this->comanda = c.comanda;
}

char *Client::getNume()
{
    return nume;
}

Comanda Client::getComanda()
{
    return this->comanda;
}

void Client::setNume(const char *nume)
{
    strcpy(this->nume, nume);
}

void Client::setComanda(const Comanda &comanda)
{
    // cout << "\nComanda primita: " << comanda << "\n";
    this->comanda = comanda;
    //cout << "Id:" << this->comanda.getId() << "\n";
    // cout << "Comanda copiata:" << this->comanda << "\n";
}

std::ostream &operator<<(std::ostream &out, const Client &c)
{
    Comanda comanda = c.comanda;

    out << "Nume: " << c.nume << "\n";
    out << "Comanda ID: " << comanda.getId() << "\n";
    out << "Data comenzii: " << comanda.getZi() << "/" << comanda.getLuna() << "/" << comanda.getAn() << "\n";
    out << "Produse comandate:" << "\n";

    float sum = 0;
    for (int i = 0; i < comanda.getNrProduse(); i++)
    {
        Produs& p = comanda.getProdus(i);
        out << p.getCantitate() << " X " << p.getDenumire() << " (" << p.getPret() << ")" << "\n";
        sum += p.getPret() * p.getCantitate();
    }
    out << "Total comanda: " << sum << " RON";
    return out;
}

Client &Client::operator=(const Client &c)
{
    strcpy(this->nume, c.nume);
    this->comanda = c.comanda;
    return *this;
}
