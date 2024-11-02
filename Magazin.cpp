#include <iostream>
#include <fstream>
#include <istream>
#include <string.h>
#include "Produs.h"
#include "Comanda.h"
#include "Client.h"

using namespace std;

float gasestePret(Comanda& stocMagazin, char* numeCautat)
{
    float pretCautat;
    int numarProduse = stocMagazin.getNrProduse();
    for(int i = 0 ; i < numarProduse ; i++)
    {
        Produs produsCurent = stocMagazin.getProdus(i);
        if(strcmp(produsCurent.getDenumire(),numeCautat) == 0)
        {
            pretCautat = produsCurent.getPret();
        }
    }
    return pretCautat;
}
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

Client* citireClienti(ifstream& file, int* numberOfClientsSentToMain,Comanda& stocMagazin)
{
    int numberOfClients;
    file >> numberOfClients;
    file.ignore();

    // to be sent to nain
    *numberOfClientsSentToMain = numberOfClients;

    Client* clienti = new Client[numberOfClients];
    for(int i = 0 ; i < numberOfClients ; i++)
    {
        char nume[50];
        file.getline(nume,sizeof(nume));
        //cout << nume << endl;
        int zi, luna, an, nrProduse;
        file >> zi >> luna >> an >> nrProduse;
        //cout << zi << "/" << luna <<"/" << an << " - " << nrProduse << "\n";
        clienti[i].setNume(nume);
        Comanda comandaClient(i,zi,luna,an,nrProduse);
        for(int j = 0 ; j < nrProduse ; j++)
        {
            char obiect[50];
            int numarDorit;
            file >> obiect >> numarDorit;
            file.ignore();
            //cout << obiect<< "-\n";


            // gasim pretul produsul aferent in stocul magazinului
            float pret = gasestePret(stocMagazin,obiect);
            comandaClient.setProdus(j,obiect,pret,numarDorit);


            // id = 0
            // numele e bun
            // pret = 0;
            // cantitate e bun
            //cout << comandaClient.getProdus(j)<< "\n";
            //cout << "\n";

            //cout << obiect << " " << numarDorit << "\n";
        }

        // AICI PROBLEMA
        clienti[i].setComanda(comandaClient);

        //here output the wrong comanda, with 0 gibberish and stuff
        //cout << clienti[i].getComanda();
    }
    return clienti;
}
