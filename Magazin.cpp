#include <iostream>
#include <fstream>
#include <istream>
#include <string.h>
#include "Produs.h"
#include "Comanda.h"
#include "Client.h"

using namespace std;

float gasestePret(Comanda &stocMagazin, char *numeCautat)
{
    float pretCautat;
    int numarProduse = stocMagazin.getNrProduse();
    for (int i = 0; i < numarProduse; i++)
    {
        Produs &produsCurent = stocMagazin.getProdus(i);
        if (strcmp(produsCurent.getDenumire(), numeCautat) == 0)
        {
            pretCautat = produsCurent.getPret();
        }
    }
    return pretCautat;
}

// cauta in toti clientii produsele, si le scade cantitatea respectiva din stocul magazinului
// rezultand stocul actualizat
Comanda actualizeazaStoc(Comanda stoculMagazinului, Client *totalClienti, int numarClienti)
{
    if (numarClienti <= 0)
    {
        return stoculMagazinului;
    }
    Comanda stocActualizat = stoculMagazinului;

    for (int i = 0; i < numarClienti; i++)
    {
        // fixam comanda clientului curent
        Comanda comandaClientCurent = totalClienti[i].getComanda();

        for (int j = 0; j < comandaClientCurent.getNrProduse(); j++)
        {
            // fixam produsul clientului curent
            Produs produsDinComandaClientului = comandaClientCurent.getProdus(j);

            // iteram prin tot stocul magazinului
            for (int k = 0; k < stocActualizat.getNrProduse(); k++)
            {
                // lucram cu referint pt a schimba produsul in sine , nu copia
                Produs &produsStocCurent = stocActualizat.getProdus(k);

                if (strcmp(produsStocCurent.getDenumire(), produsDinComandaClientului.getDenumire()) == 0)
                {
                    int cantitateNoua = produsStocCurent.getCantitate() - produsDinComandaClientului.getCantitate();
                    produsStocCurent.setCantitate(cantitateNoua);
                    break; // daca am gasit produsul in stoc, nu mai iteram prin restul stocului, nu are rost
                }
            }
        }
    }

    return stocActualizat;
}
Comanda citireStoc(std::ifstream &file)
{
    int numberOfProducts;

    // problem here
    file >> numberOfProducts;
    if (file.fail() || numberOfProducts <= 0)
    {
        cout << "n avem stoc";
        return Comanda(); // Return an empty Comanda
    }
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

Client *citireClienti(ifstream &file, int *numberOfClientsSentToMain, Comanda &stocMagazin, ofstream &out)
{
    int numberOfClients;
    file >> numberOfClients;
    cout << numberOfClients << "------------------------\n";
    if (file.fail() || numberOfClients < 0)
    {
        cout << "n avem clienti";
        /// out << "Nu exista clienti in magazin." << endl;
        return NULL; // Return an empty
    }
    file.ignore();

    // to be sent to main
    *numberOfClientsSentToMain = numberOfClients;

    Client *clienti = new Client[numberOfClients];
    cout << "sunt in citireClienti si avem " << numberOfClients << " clienti.\n";
    cout << "vezi ca da";
    if (!clienti)
    {
        cout << "Eroare de alocare a memoriei pentru clienți." << endl;
        return NULL;
    }
    cout << "urmeaza sa alocam spatiu....";
    for (int i = 0; i < numberOfClients; i++)
    {
        cout << "suntem in for";
        char nume[50];
        file.getline(nume, sizeof(nume));
        // cout << nume << endl;
        int zi, luna, an, nrProduse;
        file >> zi >> luna >> an >> nrProduse;
        // cout << zi << "/" << luna <<"/" << an << " - " << nrProduse << "\n";
        clienti[i].setNume(nume);
        Comanda comandaClient(i, zi, luna, an, nrProduse);
        for (int j = 0; j < nrProduse; j++)
        {
            char obiect[50];
            int numarDorit;
            file >> obiect >> numarDorit;
            file.ignore();
            // cout << obiect<< "-\n";

            // gasim pretul produsul aferent in stocul magazinului
            float pret = gasestePret(stocMagazin, obiect);
            comandaClient.setProdus(j, obiect, pret, numarDorit);

            // cout << obiect << " " << numarDorit << "\n";
        }

        // cout << "Id: " << comandaClient.getId()<< "\n";
        clienti[i].setComanda(comandaClient);
        // Comanda c = clienti[i].getComanda();
        // cout << c.getId() << "\n";

        // cout << clienti[i].getComanda();
    }
    return clienti;
}
