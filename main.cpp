#include <iostream>
#include <fstream>
#include "Produs.h"
#include "Comanda.h"
#include "Client.h"
#include "Magazin.h"

using namespace std;

int main(int argc, char* argv[])
{

    /* std::cout << argv[1] << std::endl;
     std::cout << argv[2] << std::endl;*/

    //TODO: nu scrieti cod functional aici, implementati clasele sau functii care sa rezolve
    // pastrati main-ul cat mai curat si simplu de inteles

    ifstream fProduse(argv[1]);
    ifstream fClienti(argv[2]);

    char outStocRamas[50] = "output_stoc_ramas.txt";
    char outComenzi[50] = "output_comenzi.txt";

    ofstream fOutStocRamas(outStocRamas);
    ofstream fOutComenzi(outComenzi);

    /// merge :D
    // ce citim din fisierul produse.txt (argv[1]) este practic o comanda, dpdv al claselor
    Comanda stoculMagazinului = citireStoc(fProduse);

    // daca id ul este 0, adica daca n am citit bine
    if(stoculMagazinului.getId() == -2)
    {
        fOutComenzi << "Nu exista clienti in magazin.";
        return 0;
    }
    //cout << stoculMagazinului;

    // citirea tuturor clientilor din comenzi.txt, argv[2]
    int numarClienti = 0;
    Client* totalClienti = citireClienti(fClienti,&numarClienti,stoculMagazinului,fOutComenzi);
    if(totalClienti== NULL)
    {
        fOutStocRamas << "Stoc ramas";
        return 0;
    }
    for(int i = 0 ; i < numarClienti; i++)
    {
        cout << totalClienti[i];
        if(i!=numarClienti-1)
        {
            cout << "\n\n";
        }
    }
    for(int i = 0 ; i < numarClienti ; i++)
    {
        fOutComenzi << totalClienti[i];
        if(i!=numarClienti-1)
        {
            fOutComenzi << "\n\n";
        }
    }

    fOutComenzi.close();

    /* Produs p1(1, "ana", 2, 3);
     Produs p(p1);
     p1.printProdus();
     p.printProdus();

     Produs p2 = p1;
     p2.printProdus();

     Produs p3;
     p3.printProdus();
     cout << p1;

    */

    Comanda c;
    return 0;
}
