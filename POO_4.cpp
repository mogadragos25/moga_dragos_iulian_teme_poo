#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>

using namespace std;

class Companie 
{
    private:
        char* nume_companie;
        const int id_companie;
        float cifra_afaceri;
    public:

    Companie() : id_companie(0) 
    {
        this->nume_companie = nullptr;
        this->cifra_afaceri = 0;
    }

    Companie(int id) : id_companie(id) 
    {
        this->nume_companie = nullptr;
        this->cifra_afaceri = 0;
    }

    int getIdCompanie()  
    {
        return this->id_companie;
    }

    void setNumeCompanie(char* nume) 
    {
        if (this->nume_companie != nullptr) 
        {
            delete[] this->nume_companie;
        }
        if (nume != nullptr) 
        {
            this->nume_companie = new char[strlen(nume) + 1];
            strcpy(this->nume_companie, nume);
        }
        else 
        {
            this->nume_companie = nullptr;
        }
    }

    void operator=(const Companie& c) 
    {
        if (this->nume_companie != nullptr) 
        {
            delete[] this->nume_companie;
        }
        if (c.nume_companie != nullptr) 
        {
            this->nume_companie = new char[strlen(c.nume_companie) + 1];
            strcpy(this->nume_companie, c.nume_companie);
        }
        else 
        {
            this->nume_companie = nullptr;
        }
        this->cifra_afaceri = c.cifra_afaceri;
    }

    void afisare() 
    {
        cout << "ID Companie: " << this->id_companie << endl;
        if (this->nume_companie != nullptr) 
        {
            cout << "Nume Companie: " << this->nume_companie << endl;
        }
        else 
        {
            cout << "Nume Companie: NULL" << endl;
        }
        cout << "Cifra de afaceri: " << this->cifra_afaceri << endl;
    }

     ~Companie() 
    {
        if (this->nume_companie != nullptr) 
        {
            delete[] this->nume_companie;
        }
    }
};

int main() 
{
    Companie c1;
    cout << "Constructor default: " << endl;
    c1.afisare();
    cout << endl;

    Companie c2(101);
    cout << "Constructor cu un parametru: " << endl;
    c2.afisare();
    cout << endl;

    c2.setNumeCompanie("Google");
    cout << "Dupa setarea noului nume: " << endl;
    c2.afisare();
    cout << endl;

    cout << "ID-ul companiei 2 este: " << c2.getIdCompanie() << endl << endl;

    Companie c3(202);
    c3 = c2;
    cout << "Testare operator= " << endl;
    c3.afisare();
    cout << endl;

    return 0;
}