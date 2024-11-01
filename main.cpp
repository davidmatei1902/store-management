#include <iostream>
#include <fstream>
#include "Produs.h"
#include "Comanda.h"
#include "Client.h"
#include "Magazin.h"

using namespace std;

int main(int argc, char* argv[]) {

   /* std::cout << argv[1] << std::endl;
    std::cout << argv[2] << std::endl;*/

    //TODO: nu scrieti cod functional aici, implementati clasele sau functii care sa rezolve
    // pastrati main-ul cat mai curat si simplu de inteles

    ifstream fProduse(argv[1]);
    ifstream fClienti(argv[2]);

    // ce citim din fisierul produse.txt este practic o comanda, doar ca nu avem zi/luna/an
    Comanda stoculMagazinului = citireStoc(fProduse);

    cout << stoculMagazinului;
    //printf("%s",argv[1]);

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
