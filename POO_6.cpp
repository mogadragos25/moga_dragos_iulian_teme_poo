#include<iostream>
#include<string>
#include<stdexcept>

using namespace std;

class exceptieCustom : public runtime_error
{
public:
	exceptieCustom(const char* mesaj) : runtime_error(mesaj) {}
};

class Produs {
private: // PROTECTED: ATRIBUTELE POT FI VIZIBILE IN INTERIORUL CLASEI SI IN INTERIORUL CLASEI DERIVATE
	const int id;
	string denumire;
	float pret;
public:
	static const float PRET_MINIM;
	Produs() :id(0), denumire("Laptop"), pret(5000) {
	}

	Produs(int idP, string denumireP, float pretP) :id(idP), denumire(denumireP), pret(pretP) {
		if (pret < PRET_MINIM) {
			throw runtime_error("Pret prea mic!");
		}
	}

	virtual void afisare() {
		cout << endl << "Id: " << this->id;
		cout << endl << "Denumire: " << this->denumire;
		cout << endl << "Pret: " << this->pret;
	}

	~Produs() {
	}

	virtual float getProcentReducere() = 0;
};

const float Produs::PRET_MINIM = 1;

class ProdusRedus : public Produs
{
	private:
		float procentReducere;
	public:
		ProdusRedus() : Produs()
		{
			this->procentReducere = 0;
		}

		ProdusRedus(int idP, string denumireP, float pretP, float procentReducereP) : Produs(idP, denumireP, pretP)
		{
			this->procentReducere = procentReducereP;
		}
		void afisare()
		{
			this->Produs::afisare(); //apelare metode din clasa de baza de tip void
			cout << endl << "Procent reducere: " << this->procentReducere;
		}

		float getProcentReducere()
		{
			return this->procentReducere;
		}
};

class Operatii // interfata
{
	public:
		virtual int adunare(int a, int b) = 0;
		virtual int scadere(int a, int b) = 0;
		virtual int inmultire(int a, int b) = 0;
		virtual float impartire(int a, int b) = 0;
};

class Calculator : public Operatii
{
	public:
		Calculator() {}

		int adunare(int a, int b)
		{
			return a + b;
		}
		int scadere(int a, int b)
		{
			return a - b;
		}
		int inmultire(int a, int b)
		{
			return a * b;
		}
		float impartire(int a, int b)
		{
            return (float)a / b;
        }
};

int main() {
	/*
	try {
		Produs frigider(1, "Frigider", 0);
	}
	catch (exception e) {
		cout << endl << e.what();
	}

	Produs frigider(1, "Frigider", 5000);
	frigider.afisare();

	ProdusRedus telefon(2, "Apple Iphone 18", 6500, 10);
	telefon.afisare();
	*/
	
	Produs* vectorProduse[3];
	vectorProduse[0] = new ProdusRedus(1, "Paine", 4, 10);
	vectorProduse[1] = new ProdusRedus(2, "Zahar", 4, 10);
	vectorProduse[2] = new ProdusRedus(3, "Suc", 10, 10);

	for (int i = 0; i < 3; i++)
	{
		vectorProduse[i]->afisare();
		delete vectorProduse[i];
	}

	Produs* pProdus = new ProdusRedus();
	pProdus->afisare();
	delete pProdus;

	Operatii* calcul = new Calculator();
	cout << endl << "Adunare: " << calcul->adunare(4, 7);
	cout << endl << "Scadere: " << calcul->scadere(10, 2);
	cout << endl << "Inmultire: " << calcul->inmultire(6, 6);
	cout << endl << "Impartire: " << calcul->impartire(7, 3);

	delete calcul;
    return 0;
}
// clasele abstracte nu se pot instantia in main
// clasa abstracta contine cel putin o metoda virtuala pura (nu are implementare, doar declar)
// virtualizare: virtual in clasa main, apelare la virtualul din main in clasa derivata, pointer in main
// clasa care contine doar metode virtuale pure se numeste interfata