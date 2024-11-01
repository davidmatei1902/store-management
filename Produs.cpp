#include "Produs.h"
#include <iostream>

using namespace std;

//implementare clasa Produs

Produs::Produs(const int id, const char* denumire, const float pret, const int cantitate) : id(id), cantitate(cantitate), pret(pret)
{
    cout << "s a initializat const de copiere pt produs";
	strcpy(this->denumire, denumire);
	/*if (denumire != NULL)
	{
		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
	}
	else
	{
		this->cantitate = NULL;
	}*/
}

Produs::Produs(const Produs& p) : id(p.id), cantitate(p.cantitate), pret(p.pret)
{
	strcpy(denumire, p.denumire);
}

std::ostream& operator<<(std::ostream& out, const Produs& p)
{
	out << "Produs:\n";
	out << "Id: " << p.id << "\n";
	out << "Denumire: " << p.denumire << "\n";
	out << "Pret: " << p.pret << "\n";
	out << "Cantitate: " << p.cantitate << "\n";
	return out;
}

std::istream& operator>>(std::istream& in, Produs& p) {
	in.ignore(); // Ignorăm newline-ul rămas
	in.getline(p.denumire, sizeof(p.denumire)); // Citim denumirea
	in >> p.pret;
	in >> p.cantitate;
	return in;
}

const int Produs::getId()
{
	return id;
}
const char* Produs::getDenumire()
{
	return denumire;
}
const float Produs::getPret()
{
	return pret;
}
const int Produs::getCantitate()
{
	return cantitate;
}

void Produs::setDenumire(const char* denumire) {
	if (denumire == nullptr) {
		this->denumire[0] = '\0';
	}
	else {
		strncpy(this->denumire, denumire, sizeof(this->denumire) - 1);
		this->denumire[sizeof(this->denumire) - 1] = '\0'; // terminam cu \0
	}
}

void Produs::setPret(const float pret)
{
	this->pret = pret;
}
void Produs::setCantitate(const int cantitate)
{
	this->cantitate = cantitate;
}

Produs& Produs::operator=(const Produs& p)
{
	if (this != &p) {

		this->pret = p.pret;
		this->cantitate = p.cantitate;

		strncpy(this->denumire, p.denumire, sizeof(this->denumire) - 1);
		this->denumire[sizeof(this->denumire) - 1] = '\0';
	}
	return *this;
}

void Produs::printProdus() const
{
	cout << "\n";
	cout << "Produs:" << endl;
	cout << "Id: " << id << endl;
	cout << "Denumire: " << denumire << endl;
	cout << "Pret: " << pret << endl;
	cout << "Cantitate: " << cantitate << endl;
	cout << "\n";
}

