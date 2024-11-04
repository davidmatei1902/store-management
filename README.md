# Matei David - 322 AB

## Ce sistem de operare? Ce IDE?

- Windows 10
- Visual Studio Code (_pentru testare makefile_) si CodeBlocks (_pentru rulare unele teste locale_)

## Clase Folosite

```cpp
class Produs {
    static int nextId;              // folosit pentru instantierea id ul const
    const int id = nextId++;        // Cod unic al produsului
    char denumire[50] = "";         // Denumirea produsului (șir de caractere)
    float pret = 0;                 // Prețul produsului
    int cantitate = 0;              // Cantitatea pe stoc a produsului
public:
    ...
}

class Comanda
{
protected:
    int id = -2;                  // Id default
    int zi = 0, luna = 0, an = 0; // Data comenzii
    int nrProduse = 0;            // Numarul total de produse din comanda
    Produs *produse = NULL;       // Vector alocat dinamic pentru produsele din comanda
public:
    ...
}

class Client
{
private:
    char nume[60];   // Numele clientului
    Comanda comanda; // Comanda clientului
public:
    ...
}
```

## Explicatia Temei

- Programul citeste din 2 fisiere transmise ca parametrii in main date referitoare la **stocul unui magazin**(_argv[1]_) si **clientii magazinului** (_argv[2]_), de forma:

  ```cpp
    teste/input/testX/produse.txt       // argv[1]
    teste/input/testX/clienti.txt       // argv[2]
  ```

  - x -> numarul testuluia ferent

- Programul creeaza fisierele de output aferente testelor si citeste stocul magazinului din fisierul **produse.txt** astfel:

```cpp
 Comanda stoculMagazinului = citireStoc(fProduse);
```

functie care citeste din fisier si salveaza datele in obiectul **stoculMagazinului**.

- fProduse -> fisierul de unde se citesc
  **produsele din stocul magazinului**.
- Stocul Magazinului nefiind altceva decat o "comanda" in sine, doar ca nu ne intereseaza campurile, id, zi, luna, an ...

- Urmeaza citirea din fisierul **clienti.txt** si salvarea tuturor clientilor in main pentru ulterioara procesare, astfel:

```cpp
int numarClienti = 0;
    Client *totalClienti = citireClienti(fClienti, &numarClienti, stoculMagazinului, fOutComenzi);
```

citire care se face din nou element cu element, urmand ca **datele citite** sa fi introduse in **obiecte**.

- In main, se apeleaza functia **actualizeazaStoc**, functie care intoarce stocul actualizat, dupa ce fiecare client si-a plasat comanda.

```cpp
Comanda stocFinalMagazin = actualizeazaStoc(stoculMagazinului, totalClienti, numarClienti);
```

- Functia **actualizeazaStoc** itereaza prin toti clientii, ulterior prin fiecare comanda plasata de clienti, cautand produsul cu numele celui aflat inca in stoc.Daca il gaseste, stocul curent este actualizat, **scazand** practic produsul/produsele clientului (cantitatea lor) din cantitatea din stoc.
- La final, se paseaza stocul actualizat in main, unde se afiseaza corespunzator.

[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/dWp6iS_E)
