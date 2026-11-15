#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <exception>

using namespace std;

class telefon
{
    private:
        const int id;
        string pin;
        int nr_aplicatii;
        string* aplicatii;
        float cont_bancar;

    public:
        int sanatate_baterie;
        string fus_orar;
        string data;
        bool wifi;
        static int nr_telefoane;

    telefon (int nr_aplicatii, string pin, const string* aplicatii_initiale, float cont_bancar) : id(++nr_telefoane)
    {
        this->pin = pin;
        this->nr_aplicatii = nr_aplicatii;
        this->aplicatii = new string[this->nr_aplicatii];
        for (int i = 0; i < this->nr_aplicatii; i++)
        {
            this->aplicatii[i] = aplicatii_initiale[i];
        }
        this->cont_bancar = cont_bancar;
        this->fus_orar = "Default";
        this->data = "Default";
        this->sanatate_baterie = 100;
        this->wifi = true;
    }

    void afisare_telefon ()
    {
        cout << "ID: " << this->id << endl;
        cout << "PIN: " << this->pin << endl;
        for (int i = 0; i < this->nr_aplicatii; i++)
        {
            cout << "Aplicatia[" << i+1 << "]: " << this->aplicatii[i] << endl;
        }
        cout << "Fonduri in contul bancar: " << this->cont_bancar << endl;
        cout << endl << "Setari:" << endl;
        cout << "Fusul orar este: " << this->fus_orar << endl;
        cout << "Data este: " << this->data << endl;
        cout << "Sanatatea bateriei este: " << this->sanatate_baterie <<"%" << endl;
        if (this->wifi == true)
        {
            cout << "WiFi: Pornit" << endl;
        }
        else
        {
            cout << "WiFi Oprit" << endl;
        }
    }

    int getNr_aplicatii ()
    {
        return this->nr_aplicatii;
    }

    void setNr_aplicatii (int nr_aplicatii_nou)
    {
        if (nr_aplicatii_nou > 0)
        {
            this->nr_aplicatii = nr_aplicatii_nou;
        }
        else
        {
            throw 404;
        }
    }

    string* getAplicatii ()
    {
        if (this->nr_aplicatii <= 0 || this->aplicatii == nullptr)
        {
            return nullptr;
        }

        string* aplicatii_noi = new string[this->nr_aplicatii];
        for (int i = 0; i < this->nr_aplicatii; i++)
        {
            aplicatii_noi[i] = this->aplicatii[i];
        }
        return aplicatii_noi;
    }

    void setAplicatii(int nr_aplicatii_nou, const string *aplicatii_nou)
    {
        if (nr_aplicatii_nou > 0)
        {
            if (this->aplicatii != nullptr)
            {
                delete[] this->aplicatii;
            }
            this->nr_aplicatii = nr_aplicatii_nou;
            this->aplicatii = new string[this->nr_aplicatii];
            for (int i = 0; i < this->nr_aplicatii; i++)
            {
                this->aplicatii[i] = aplicatii_nou[i];
            }
        }
        else
        {
            throw 404;
        }
    }

    telefon (const telefon& t) :id(++nr_telefoane)
    {
        this->pin = t.pin;
        this->nr_aplicatii = t.nr_aplicatii;
        if (t.aplicatii != nullptr)
        {
            this->aplicatii = new string[t.nr_aplicatii];
            for (int i = 0; i < t.nr_aplicatii; i++)
            {
                this->aplicatii[i] = t.aplicatii[i];
            }
        }
        else
        {
            this->aplicatii = nullptr;
        }
        this->cont_bancar = t.cont_bancar;
        this->sanatate_baterie = t.sanatate_baterie;
        this->data = t.data;
        this->fus_orar = t.fus_orar;
        this->wifi = t.wifi;
    }

    void operator=(const telefon& t)
    {
        if (this == &t) return; // Evitare auto-atribuire

        this->pin = t.pin;
        this->nr_aplicatii = t.nr_aplicatii;

        if (this->aplicatii != nullptr)
        {
            delete[] this->aplicatii;
            this->aplicatii = nullptr;
        }
        if (t.aplicatii != nullptr)
        {
             this->aplicatii = new string[t.nr_aplicatii];
            for (int i = 0; i < t.nr_aplicatii; i++)
            {
                this->aplicatii[i] = t.aplicatii[i];
            }
        }
        else
        {
            this->aplicatii = nullptr;
        }
        this->cont_bancar = t.cont_bancar;
        this->sanatate_baterie = t.sanatate_baterie;
        this->data = t.data;
        this->fus_orar = t.fus_orar;
        this->wifi = t.wifi;
    }

    ~telefon()
    {
        if (this->aplicatii != nullptr)
        {
            delete[] this->aplicatii;
        }
    }

    bool operator<(const telefon& t) 
    {
        return this->nr_aplicatii < t.nr_aplicatii;
    }

    void operator+=(float baniDeAdaugat) 
    {
        this->cont_bancar += baniDeAdaugat;
    }

    bool operator!() 
    {
        return this->cont_bancar > 0;
    }

    float operator()(float baniDeAdaugat)
    {
        return this->cont_bancar + baniDeAdaugat;
    }

    string& operator[](int index) 
    {
        if (index >= 0 && index < this->nr_aplicatii) {
            return this->aplicatii[index];
        }
        else {
            throw exception();
        }
    }

    friend void operator<<(ostream& out, const telefon& t) 
    {
        out << endl << "Operator de afisare: ";
        out << endl << "ID: " << t.id;
        out << endl << "PIN: " << t.pin;
        out << endl << "Cont bancar: " << t.cont_bancar;
        out << endl << "Nr aplicatii: " << t.nr_aplicatii;
        if (t.aplicatii != nullptr) {
            out << endl << "Aplicatii instalate: ";
            for (int i = 0; i < t.nr_aplicatii - 1; i++) {
                out << t.aplicatii[i] << ", ";
            }
            out << t.aplicatii[t.nr_aplicatii - 1] << ".";
        }
        out << endl;
    }

    friend void operator>>(istream& in, telefon& t);

    telefon operator++(int) 
    {
        telefon copie = *this;
        this->cont_bancar++;
        return copie;
    }

    telefon operator++() 
    {
        this->cont_bancar++;
        return *this;
    }

    explicit operator int() 
    {
        return this->nr_aplicatii;
    }
};

int telefon::nr_telefoane = 0;

void operator>>(istream& in, telefon& t) 
{
    cout << endl << "Cont bancar: ";
    in >> t.cont_bancar;

    cout << "PIN: ";
    in >> t.pin;

    cout << "Nr aplicatii: ";
    in >> t.nr_aplicatii;

    if (t.aplicatii != nullptr) 
    {
        delete[] t.aplicatii;
        t.aplicatii = nullptr;
    }

    t.aplicatii = new string[t.nr_aplicatii];
    for (int i = 0; i < t.nr_aplicatii; i++) 
    {
        cout << "Aplicatia[" << i << "]: ";
        in >> t.aplicatii[i];
    }
}

int main()
{
    const string app[] = {"Instagram", "WhatsApp", "YouTube"};
    telefon *Samsung = new telefon(3, "0000", app, 150.5);
    
    cout << "Afisare initiala Samsung: " << endl;
    Samsung->afisare_telefon();

    cout << endl << "Testare operatori: " << endl;

    *Samsung += 50.5;
    
    if (!(*Samsung)) 
    {
        cout << endl << "Fonduri nenule in contul bancar!";
    }
    else {
        cout << endl << "Fonduri nule in contul bancar!";
    }

    cout << endl << "Apel operator functie: " << (*Samsung)(100);

    cout << *Samsung;

    telefon t1 = (*Samsung)++;
    cout << endl << "Dupa postincrementare (*Samsung)++:";
    cout << t1;
    cout << *Samsung;

    telefon t2 = ++(*Samsung);
    cout << endl << "Dupa preincrementare ++(*Samsung):";
    cout << t2;
    cout << *Samsung;

    const string aplicatii2[] = {"TikTok", "Netflix"};
    telefon *Apple = new telefon(2, "1234", aplicatii2, 300);

    cout << endl << "Afisare initiala Apple: ";
    cout << *Apple;

    if (*Samsung < *Apple) 
    {
        cout << endl << "Samsung are mai putine aplicatii decat Apple!";
    }
    else 
    {
        cout << endl << "Apple are mai putine aplicatii decat Samsung!";
    }

    (*Apple)[0] = "Spotify";
    cout << endl << "Dupa utilizare operator index Apple[0]: " << (*Apple)[0];

    cout << endl << "Apel cast explicit la int pentru Apple: " << (int)(*Apple) << endl;

    if (telefon::nr_telefoane == 1)
    {
        cout << endl << "Am construit un telefon!" << endl;
    }
    else
    {
        cout << endl << "Am construit " << telefon::nr_telefoane << " telefoane!" << endl;
    }

    delete Apple;
    delete Samsung;
    return 0;
}