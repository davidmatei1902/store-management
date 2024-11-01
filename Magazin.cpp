#include <iostream>
#include <fstream>
#include <istream>
#include "Produs.h"
#include "Comanda.h"

using namespace std;
Comanda citireStoc(std::ifstream &file)
{
    int numberOfProducts;

    // problem here
    file >> numberOfProducts;
    file.ignore();
    cout << "Products number:" << numberOfProducts << endl;

    // magazin cu id -1, restul numerelor nu conteaza
    Comanda stocMagazin(-1, 19, 2, 2005, numberOfProducts);

    for (int i = 0; i < numberOfProducts; i++)
    {
        char denumire[50];
        float pret;
        int cantitate;

        file >> denumire >> pret >> cantitate;

        /*cout << "Product: " << denumire
                  << ", Price: " << pret
                  << ", Quantity: " << cantitate << std::endl;*/
        stocMagazin.setProdus(i, denumire, pret, cantitate);
    }

    return stocMagazin;
}
