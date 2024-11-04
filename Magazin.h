#pragma once

using namespace std;

Comanda citireStoc(ifstream& file);
Client* citireClienti(ifstream& file,int* numberOfClientSentToMain,Comanda& stocMagazin,ofstream& out);

Comanda actualizeazaStoc(Comanda stoculMagazinului,Client* totalClienti, int numarClienti);
