#include <iostream>
#include <ostream>
#include "Comanda.h"

using namespace std;
// implementare clasa Comanda

Comanda::Comanda(int id, int zi, int luna, int an, int nrProduse) : zi(zi), luna(luna), an(an), nrProduse(nrProduse)
{
    this->id = id;
    if (nrProduse > 0)
    {
        this->produse = new Produs[nrProduse];
    }
}

Comanda::Comanda(const Comanda &c) : id(c.id), zi(c.zi), luna(c.luna), an(c.an), nrProduse(c.nrProduse)
{
    produse = new Produs[nrProduse];

    for (int i = 0; i < nrProduse; i++)
    {
        this->produse[i] = c.produse[i];
    }
}

int Comanda::getId()
{
    return id;
}
int Comanda::getZi()
{
    return zi;
}
int Comanda::getLuna()
{
    return luna;
}
int Comanda::getAn()
{
    return an;
}
int Comanda::getNrProduse()
{
    return nrProduse;
}
Produs *Comanda::getProduse()
{
    return produse;
}
void Comanda::setId(const int id)
{
    this->id = id;
}
void Comanda::setZi(const int zi)
{
    this->zi = zi;
}
void Comanda::setLuna(const int luna)
{
    this->luna = luna;
}
void Comanda::setAn(const int an)
{
    this->an = an;
}
void Comanda::setNrProduse(const int nrProduse)
{
    this->nrProduse = nrProduse;
}
void Comanda::setProduse(Produs *produse)
{
    for (int i = 0; i < this->nrProduse; i++)
    {
        this->produse[i] = produse[i];
    }
}

void Comanda::setProdus(int index, const char *denumire, float pret, int cantitate)
{
    if (index < 0 || index >= nrProduse)
    {
        std::cerr << "Index out of bounds in setProdus." << std::endl;
        return;
    }
    produse[index].setDenumire(denumire);
    produse[index].setPret(pret);
    produse[index].setCantitate(cantitate);
}

Comanda &Comanda::operator=(const Comanda &c)
{
    if (this == &c)
    {
        return *this;
    }

    // this->Produs::operator=(c);

    this->id = c.id;
    this->zi = c.zi;
    this->luna = c.luna;
    this->an = c.an;
    this->nrProduse = c.nrProduse;

    delete[] produse;
    produse = new Produs[nrProduse];
    for (int i = 0; i < nrProduse; i++)
    {
        produse[i] = c.produse[i];
    }

    return *this;
}

std::ostream &operator<<(std::ostream &out, const Comanda &c)
{
    out << "\nComanda Id: " << c.id << "\n";
    out << "Data Comenzii: " << c.zi << "/" << c.luna << "/" << c.an << "\n";
    out << "Produse Comandate:" << "\n";
    for (int i = 0; i < c.nrProduse; i++)
    {
        out << c.produse[i];
    }
    out << "\n";
    return out;
}

Produs &Comanda::getProdus(int index)
{
    if (index < 0 || index > nrProduse)
    {
        cout << "err, out of bound";
    }
    return produse[index];
}

void Comanda::afiseazaStocRamas(ostream &out)
{
    for (int i = 0; i < this->nrProduse; i++)
    {
        Produs produsCurent = this->produse[i];
        out << i << ". " << produsCurent.getDenumire() << ": " << produsCurent.getCantitate() << ", " << "Pret: " << produsCurent.getPret();
        if (i < this->nrProduse - 1)
        {
            out << "\n";
        }
    }
}

Comanda::~Comanda()
{
    delete[] produse;
}
