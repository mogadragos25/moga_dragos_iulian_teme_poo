#include <iostream>
#include <string>

using namespace std;

class Calatorie
{
private:
	float pret = 0;

public:
	Calatorie() {}
	Calatorie(float pret)
	{
		this->pret = pret;
	}

	float getPret()
	{
		return this->pret;
	}
};

class Vacanta
{
private:
	// relatie 1:1
	Calatorie calatorie;

	// relatie 1:m
	/*
	Calatorie* calatorii;
	int nrCalatorii;
	*/

	string destinatie;

public:
	Vacanta(string dest, float pret)
	{
		this->destinatie = dest;
		this->calatorie = Calatorie(pret);
	}

	Calatorie getCalatorie()
	{
		return this->calatorie;
	}

	Vacanta(const Vacanta& v)
	{
		this->destinatie = v.destinatie;
		this->calatorie = v.calatorie;
	}

	/*
	Vacanta(int nrC, string dest, float* preturi)
	{
		this->nrCalatorii = nrC;
		this->destinatie = dest;
		this->calatorii = new Calatorie[nrC];
		for (int i = 0; i < nrC; i++)
		{
			this->calatorii[i] = Calatorie(preturi[i]);
		}
	}

	Calatorie& operator[](int index)
	{
		if (index >= 0 && index < this->nrCalatorii)
		{
			return this->calatorii[index];
		}
		else
		{
			throw "Index-ul este in afara intervalului!";
		}
	}

	Vacanta(const Vacanta& v)
	{
		this->nrCalatorii = v.nrCalatorii;
		this->destinatie = v.destinatie;
		if (v.calatorii != nullptr)
		{
			this->calatorii = new Calatorie[v.nrCalatorii];
			for (int i = 0; i < v.nrCalatorii; i++)
			{
				this->calatorii[i] = v.calatorii[i];
			}
		}
		else
		{
			this->calatorii = nullptr;
		}
	}

	~Vacanta()
	{
		if (this->calatorii != nullptr)
		{
			delete[] this->calatorii;
		}
	}
	*/

	string getDestinatie()
	{
		return this->destinatie;
	}
};

int main()
{
	Vacanta v1("Budapesta", 500);
	cout << endl << "Pretul calatoriei din " << v1.getDestinatie() << " este de " << v1.getCalatorie().getPret() << " euro.";

	Vacanta v2 = v1;
	cout << endl << "Pretul pentru a doua vacanta in " << v2.getDestinatie() << " este de " << v2.getCalatorie().getPret() << " euro.";
	
	/*
	float* preturi = new float[2] {500, 860};
	Vacanta v1(2, "Budapesta", preturi);
	cout << endl << "Pretul prime calatorii din " << v1.getDestinatie() << " este de " << v1[0].getPret() << " euro.";

	delete[] preturi;

	Vacanta v2 = v1;

	cout << endl << "Pretul pentru a doua calatorie din " << v1.getDestinatie() << " este de " << v1[1].getPret() << " euro.";
	*/

	return 0;
}