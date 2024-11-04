#include <iostream>
#include <fstream>
#include "Produs.h"
#include "Comanda.h"
#include "Client.h"
#include "Magazin.h"

using namespace std;

int Produs::nextId = 0;

int main(int argc, char *argv[])
{
    ifstream fProduse(argv[1]); // produse.txt
    ifstream fClienti(argv[2]); // clienti.txt

    char outStocRamas[50] = "output_stoc_ramas.txt";
    char outComenzi[50] = "output_comenzi.txt";

    ofstream fOutStocRamas(outStocRamas);
    ofstream fOutComenzi(outComenzi);

    // Citirea stocului inițial din fisierul produse.txt
    Comanda stoculMagazinului = citireStoc(fProduse);

    // Verificăm dacă am citit corect stocul
    /**if (stoculMagazinului.getId() == -2 )
    {
        fOutComenzi << "Nu exista clienti in magazin.";
        fOutStocRamas << "Stoc ramas";
        return 0;
    }*/
    cout << stoculMagazinului;

    // Citirea clienților din fisierul clienti.txt
    int numarClienti = 0;
    Client *totalClienti = citireClienti(fClienti, &numarClienti, stoculMagazinului, fOutComenzi);

    // stocMagazin.id == -2 => stocul este gol, constructor default |||||| numarClienti e 0
    if (stoculMagazinului.getId() == -2 && numarClienti == 0)
    {
        fOutComenzi << "Nu exista clienti in magazin.";
        fOutStocRamas << "Stoc ramas";
        return 0;
    }

    // daca nu avem DOAR clienti, afisam ca nu avem si continuam programul
    if(numarClienti == 0)
    {
        fOutComenzi << "Nu exista clienti in magazin.";
    }

    // Dacă nu avem clienți
    /*if (totalClienti == NULL)
    {
        fOutStocRamas << "\n";
        stoculMagazinului.afiseazaStocRamas(fOutStocRamas);
        return 0;
    }*/


    // daca am ajuns aici, inseamna ca avem stoc ramas si clienti in fisiere
    fOutStocRamas << "Stoc ramas";
    fOutStocRamas << "\n";

    cout << "Numar clienti: " << numarClienti << "\n";
    // Afișarea comenzilor clienților în consola și fișier
    for (int i = 0; i < numarClienti; i++)
    {
        cout << totalClienti[i];
        fOutComenzi << totalClienti[i];
        if (i != numarClienti - 1)
        {
            cout << "\n\n";
            fOutComenzi << "\n\n";
        }
    }
    cout << "\n\n";

    Comanda stocFinalMagazin = actualizeazaStoc(stoculMagazinului, totalClienti, numarClienti);

    stocFinalMagazin.afiseazaStocRamas(cout);
    stocFinalMagazin.afiseazaStocRamas(fOutStocRamas);

    fOutComenzi.close();
    fOutStocRamas.close();

    return 0;
}
