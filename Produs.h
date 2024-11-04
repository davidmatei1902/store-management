#ifndef PRODUS_H
#define PRODUS_H

#include <iostream>
#include <cstring>
#include <ostream>
#include <istream>

class Produs {
    static int nextId;
    const int id = nextId++;           // Cod unic al produsului
    char denumire[50] = "";      // Denumirea produsului (șir de caractere)
    float pret = 0;             // Prețul produsului
    int cantitate = 0;          // Cantitatea pe stoc a produsului
public:
    // TODO: de implementat
    Produs() = default;
    Produs(const int id, const char* denumire, const float pret, const int cantitate);
    Produs(const Produs& p);
    Produs(int value) : id(value) {};

    const int getId();
    const char* getDenumire();
    const float getPret();
    const int getCantitate();

    void setDenumire(const char*);
    void setPret(const float);
    void setCantitate(const int);

    Produs& operator=(const Produs& p);
    friend std::ostream& operator<<(std::ostream& out, const Produs& p);
    friend std::istream& operator>>(std::istream& in, Produs& p);

    void printProdus() const;
};

#endif
