#include "Comanda.h"

//implementare clasa Comanda

Comanda::Comanda(int id, int zi, int luna, int an, Produs* produse, int nrProduse) : id(id), zi(zi), luna(luna), an(an), nrProduse(nrProduse)
{
	this->produse = new Produs[nrProduse];

	for (int i = 0; i < nrProduse; i++)
	{
		this->produse[i] = produse[i];
	}
}

Comanda::Comanda(const Comanda& c) : id(c.id), zi(c.zi), luna(c.luna), an(c.an), nrProduse(c.nrProduse)
{
	this->produse = new Produs[c.nrProduse];

	for (int i = 0; i < c.nrProduse; i++)
	{
		this->produse[i] = produse[i];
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
Produs* Comanda::getProduse()
{
	return produse;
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
void Comanda::setProduse(Produs* produse)
{
	for (int i = 0; i < this->nrProduse; i++)
	{
		this->produse[i] = produse[i];
	}
}

Comanda& Comanda::operator=(const Comanda& c)
{
	if (this == &c)
	{
		return *this;
	}

	//
	this->Produs::operator=(c);
	
	this->id = c.id;
	this->zi = c.zi;
	this->luna = c.luna;
	this->an = c.an;
	this->nrProduse = c.nrProduse;

	delete[] produse;
	produse = new Produs[nrProduse];
	for (int i = 0; i < nrProduse; i++) {
		produse[i] = c.produse[i];
	}

	return *this;
}

Comanda::~Comanda()
{
	delete[] produse;
}