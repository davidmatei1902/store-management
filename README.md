# Store Data Management

This project involves creating a program in **C++** for managing store data, utilizing **object-oriented programming (OOP)** principles and handling text files for input and output operations.

The program requires two input files:

- `produse.txt` – Contains the store's product list, where each product has a name, price, and available quantity.
- `clienti.txt` – Contains client information along with their orders. Each client has a collection of orders specifying which products were ordered and in what quantities.

## Classes Used

```cpp
class Produs {
    static int nextId;              // Used for generating unique IDs
    const int id = nextId++;        // Unique product ID
    char denumire[50] = "";         // Product name
    float pret = 0;                 // Product price
    int cantitate = 0;              // Quantity in stock
public:
    ...
}

class Comanda
{
protected:
    int id = -2;                  // Default ID
    int zi = 0, luna = 0, an = 0; // Order date
    int nrProduse = 0;            // Total number of products in the order
    Produs *produse = NULL;       // Dynamically allocated array of products
public:
    ...
}

class Client
{
private:
    char nume[60];   // Client name
    Comanda comanda; // Client's order
public:
    ...
}
```

## Project Explanation

- The program reads from two files passed as command-line arguments in `main`: the **store stock** (`argv[1]`) and the **store clients** (`argv[2]`), formatted as follows:

  ```cpp
    teste/input/testX/produse.txt       // argv[1]
    teste/input/testX/clienti.txt       // argv[2]
  ```

  - x -> the test number

- The program creates output files for each test and reads the store stock from the file produse.txt as follows:

```cpp
 Comanda stoculMagazinului = citireStoc(fProduse);
```

This function reads from the file and stores the data in the **stoculMagazinului** object.

- `fProduse` → the file from which the **store products** are read.  
- The store stock is essentially treated as a "Comanda" object itself, but fields like id, day, month, year are ignored.

Next, the program reads from the file **clienti.txt** and stores all clients in `main` for further processing, as follows:

```cpp
int numarClienti = 0;
Client *totalClienti = citireClienti(fClienti, &numarClienti, stoculMagazinului, fOutComenzi);
```
Each element is read one by one, and the read data is stored in objects.

In `main`, the function **actualizeazaStoc** is called, which returns the updated stock after each client has placed their order:

```cpp
Comanda stocFinalMagazin = actualizeazaStoc(stoculMagazinului, totalClienti, numarClienti);
```
- The **actualizeazaStoc** function iterates through all clients and then through each order placed by the clients, searching for the product by name in the current stock. If found, the stock is updated by **subtracting** the quantity ordered by the client from the available quantity in stock.

- Finally, the updated stock is returned to main, where it is displayed accordingly.