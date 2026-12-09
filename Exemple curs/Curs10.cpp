#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class Drona;

class Pilot
{
	Drona* drona = nullptr;
};

class Drona
{
private:
	const int autonomieMaxima;
	string model;
	int* durataZilnicaZbor = nullptr;
	int nrZile = 0;

protected:
	string producator;
	float nivelBaterie = 0;
public:
	float altitudine = 0;
	static float altitudineMaxima;

	//Drona()
	//{
	//	model = "N/A";
	//	producator = "N/A";
	//	nivelBaterie = 1;
	//}

	Drona(string _producator = "N/A", string _model = "N/A") :
		autonomieMaxima(25)
	{
		this->producator = _producator;
		this->model = _model;
		nivelBaterie = 1;
	}

	Drona(int nivelBaterie, int autonomieInMinute) :
		autonomieMaxima(autonomieInMinute)
	{
		this->nivelBaterie = nivelBaterie;
		model = "N/A";
		producator = "N/A";
	}

	Drona(const int* durataZilnicaZbor, int nrZile) :
		autonomieMaxima(25)
	{
		if (nrZile > 0 or durataZilnicaZbor != nullptr)
		{
			this->nrZile = nrZile;
			this->durataZilnicaZbor = new int[nrZile];
			for (int i = 0; i < nrZile; i++)
			{
				this->durataZilnicaZbor[i] = 
					durataZilnicaZbor[i];
			}
		}
	}

	Drona(const Drona& drona) :
		autonomieMaxima(drona.autonomieMaxima)
	{
		producator = drona.producator;
		model = drona.model;
		nivelBaterie = drona.nivelBaterie;
		altitudine = drona.altitudine;

		if (drona.nrZile > 0 && drona.durataZilnicaZbor != nullptr)
		{
			this->nrZile = drona.nrZile;
			this->durataZilnicaZbor = new int[nrZile];
			for (int i = 0; i < nrZile; i++)
			{
				this->durataZilnicaZbor[i] =
					drona.durataZilnicaZbor[i];
			}
		}
	}

	Drona& operator=(const Drona& drona)
	{
		if (this != &drona)
		{
			delete[] durataZilnicaZbor;
		
			producator = drona.producator;
			model = drona.model;
			nivelBaterie = drona.nivelBaterie;
			altitudine = drona.altitudine;

			if (drona.nrZile > 0 && drona.durataZilnicaZbor != nullptr)
			{
				this->nrZile = drona.nrZile;
				this->durataZilnicaZbor = new int[nrZile];
				for (int i = 0; i < nrZile; i++)
				{
					this->durataZilnicaZbor[i] =
						drona.durataZilnicaZbor[i];
				}
			}
			else
			{
				this->durataZilnicaZbor = nullptr;
				this->nrZile = 0;
			}
		}
		return *this;
	}


	~Drona()
	{
		delete[] durataZilnicaZbor;
		durataZilnicaZbor = nullptr;
	}

	string getModel() const
	{
		return model;
	}

	void setModel(string model)
	{
		if (model.length() > 1)
		{
			this->model = model;
		}
	}

	int getNrZile() const
	{
		return this->nrZile;
	}

	int* getDurataZilnicaZbor() const
	{
		if (durataZilnicaZbor != nullptr)
		{
			int* copie = new int[nrZile];
			for (int i = 0; i < nrZile; i++)
			{
				copie[i] = durataZilnicaZbor[i];
			}
			return copie;
		}
		else
		{
			return nullptr;
		}
	}

	int getDurataZilnicaZbor(int index) const
	{
		if (index >= 0 && index < nrZile && durataZilnicaZbor != nullptr)
		{
			return durataZilnicaZbor[index];
		}
		else return -1;
	}


	static float nivelMediuBaterie(Drona* drone, int nrDrone)
	{
		if (drone == nullptr || nrDrone <= 0)
		{
			return 0;
		}

		float suma = 0;

		for (int i = 0; i < nrDrone; i++)
		{
			suma += drone[i].nivelBaterie;
		}
		return suma / nrDrone;
	}

	Drona& operator++()
	{
		this->nivelBaterie++;
		return *this;
	}

	Drona operator++(int)
	{
		Drona copie = *this;
		this->nivelBaterie++;
		return copie;
	}

	Drona operator+(const Drona& d)
	{
		Drona copie = *this;
		copie.nivelBaterie = nivelBaterie + d.nivelBaterie;
		return copie;
	}

	Drona operator+(int x)
	{
		Drona copie = *this;
		copie.nivelBaterie += x;
		return copie;
	}

	int& operator[](int index) const
	{
		if (index >= 0 && index < nrZile)
		{
			return durataZilnicaZbor[index];
		}
		else throw exception("Index invalid");
	}

	explicit operator int() const
	{
		return nivelBaterie;
	}

	void urca(float metri);

	friend ostream& operator<<(ostream&, const Drona&);
	friend istream& operator>>(istream&, Drona&);
	friend ofstream& operator<<(ofstream& f, const Drona& d);
};
float Drona::altitudineMaxima = 120;

void Drona::urca(float metri)
{
	altitudine += metri;
}

Drona ridicaCuUnMetru(Drona drona)
{
	drona.altitudine++;
	return drona;
}

Drona operator+(int x, Drona d)
{
	return d + x;
}

ostream& operator<<(ostream& out, const Drona& d)
{
	out << "Autonomie maxima: " << d.autonomieMaxima << endl;
	out << "Producator: " << d.producator << endl;
	out << "Model: " << d.model << endl;
	out << "Altitudine: " << d.altitudine << endl;
	out << "Nivel baterie: " << d.nivelBaterie << endl;
	out << "Nr zile zbor: " << d.nrZile << endl;
	out << "Durate zilnice zbor: ";
	if (d.durataZilnicaZbor != nullptr) 
	{
		for (int i = 0; i < d.nrZile; i++)
		{
			out << d.durataZilnicaZbor[i] << " ";
		}
	}
	out << endl;

	return out;
}

ofstream& operator<<(ofstream& f, const Drona& d)
{
	if (f.is_open())
	{
		f << d.producator.c_str() << endl;
		f << d.model.c_str() << endl;
		f << d.altitudine << endl;
		f << d.nivelBaterie << endl;
		f << d.nrZile << endl;
		if (d.durataZilnicaZbor != nullptr)
		{
			for (int i = 0; i < d.nrZile; i++)
			{
				f << d.durataZilnicaZbor[i] << endl;
			}
		}
	}
	return f;
}

istream& operator>>(istream& in, Drona& d)
{
	cout << "Producator: ";
	in >> ws;
	getline(in, d.producator);
	cout << "Model: ";
	getline(in, d.model);
	cout << "Altitudine: ";
	in >> d.altitudine;
	cout << "Nivel baterie: ";
	in >> d.nivelBaterie;

	delete[] d.durataZilnicaZbor;
	d.durataZilnicaZbor = nullptr;

	cout << "Nr zile zbor: ";
	in >> d.nrZile;
	if (d.nrZile > 0) 
	{
		d.durataZilnicaZbor = new int[d.nrZile];

		cout << "Durate zilnice zbor: ";
		for (int i = 0; i < d.nrZile; i++)
		{
			in >> d.durataZilnicaZbor[i];
		}
	}
	else
	{
		d.nrZile = 0;
	}

	return in;
}

class DronaLivrare : public Drona
{
private:
	int sarcinaMaxima = 0;
	float nivelBaterie = 0;
	char* companieLivrari = nullptr;

public:
	DronaLivrare()
	{
		this->nivelBaterie = 15;
		this->Drona::nivelBaterie = 25;
	}

	DronaLivrare(string producator, string model, int sarcinaMaxima, 
		const char* companie) : Drona(producator, model)
	{
		this->sarcinaMaxima = sarcinaMaxima;
		if (companie != nullptr)
		{
			this->companieLivrari = new char[strlen(companie) + 1];
			strcpy_s(this->companieLivrari, strlen(companie) + 1, companie);
		}
	}

	DronaLivrare(const DronaLivrare& d) : Drona(d)
	{
		this->sarcinaMaxima = d.sarcinaMaxima;
		this->nivelBaterie = d.nivelBaterie;
		if (d.companieLivrari != nullptr)
		{
			this->companieLivrari = new char[strlen(d.companieLivrari) + 1];
			strcpy_s(this->companieLivrari, strlen(d.companieLivrari) + 1, 
				d.companieLivrari);
		}
	}

	DronaLivrare& operator=(const DronaLivrare& d)
	{
		if (this != &d)
		{
			Drona::operator=(d);

			delete[] companieLivrari;
			companieLivrari = nullptr;

			this->sarcinaMaxima = d.sarcinaMaxima;
			this->nivelBaterie = d.nivelBaterie;
			if (d.companieLivrari != nullptr)
			{
				this->companieLivrari = new char[strlen(d.companieLivrari) + 1];
				strcpy_s(this->companieLivrari, strlen(d.companieLivrari) + 1,
					d.companieLivrari);
			}
		}
		return *this;
	}

	~DronaLivrare()
	{
		delete[] companieLivrari;
	}

	DronaLivrare operator++(int)
	{
		DronaLivrare copie = *this;
		this->nivelBaterie++;
		return copie;
	}

	friend ostream& operator<<(ostream& out, const DronaLivrare& d);
	friend istream& operator>>(istream& in, DronaLivrare& d);
	friend ofstream& operator<<(ofstream& out, const DronaLivrare& d);
};

ostream& operator<<(ostream& out, const DronaLivrare& d)
{
	out << (Drona)d;
	out << "Sarcina maxima: " << d.sarcinaMaxima << endl;
	return out;
}

ofstream& operator<<(ofstream& f, const DronaLivrare& d)
{
	if (f.is_open())
	{
		f << (Drona)d;
		f << d.sarcinaMaxima << endl;
	}
	return f;
}

istream& operator>>(istream& in, DronaLivrare& d)
{
	in >> (Drona&)d;
	cout << "Sacina maxima: ";
	in >> d.sarcinaMaxima;
	return in;
}

int main()
{
	Drona dronaFilmare("DJI", "Mavic 3");
	Drona dronaLivrare;

	dronaFilmare.altitudine = 20;
	dronaFilmare.urca(50);
	cout << dronaFilmare.altitudine << endl;
	//dronaFilmare.nivelBaterie = 70;

	Drona* pDronaHobby = new Drona();
	(*pDronaHobby).urca(30);
	cout << pDronaHobby->altitudine << endl;
	delete pDronaHobby;
	pDronaHobby = nullptr;

	Drona* pDronaLivrare = new Drona("Wingcopter", "198");
	//...
	delete pDronaLivrare;
	pDronaLivrare = nullptr;

	Drona altaDrona("Parrot");
	altaDrona.setModel("Anafi");
	cout << altaDrona.getModel() << endl;
	Drona dronaAgricola(50, 40);

	Drona dronaMilitara(dronaAgricola);
	Drona dronaRezerva = dronaAgricola;
	dronaRezerva.altitudine = 100;
	Drona dronaRezerva2 = ridicaCuUnMetru(dronaRezerva);

	cout << Drona::altitudineMaxima << endl;
	dronaRezerva2.altitudineMaxima = 150;
	cout << Drona::altitudineMaxima << endl;

	Drona drone[]{ dronaFilmare, dronaLivrare };
	cout << Drona::nivelMediuBaterie(drone, 2) << endl;

	int durateZbor[]{ 1, 2, 1 };
	Drona drona2(durateZbor, 3);
	durateZbor[0] = -5;

	const int* durate = drona2.getDurataZilnicaZbor();
	int* pointer = (int*)durate;
	pointer[0] = -10;

	delete[] pointer;
	pointer = nullptr;

	for (int i = 0; i < drona2.getNrZile(); i++)
	{
		cout << drona2.getDurataZilnicaZbor(i) << " ";
	}
	cout << endl;
	Drona drona3(drona2);
	Drona drona4 = drona2;
	Drona drona5;
	dronaLivrare = drona2;
	drona5.operator=(dronaLivrare.operator=(drona2));

	drona5 = ++drona4; //drona4.operator++()
	drona3 = drona2++;

	drona4 = drona2 + drona5;

	drona5 = drona2 + 25;
	drona5 = 20 + drona2;

	// cin >> drona5;
	cout << drona5 << endl;

	try
	{
		cout << drona5[10] << endl;
	}
	catch (const exception& e)
	{
		cout << e.what() << endl;
	}
	catch (int code)
	{
		cout << code << endl;
	}
	catch (...)
	{
		cout << "error" << endl;
	}

	DronaLivrare dronaLivrare1;
	DronaLivrare dronaLivrare2("DJI", "Mark 2", 10, "Glovo");

	dronaFilmare = dronaLivrare1;

	dronaLivrare1++;
	cin >> dronaLivrare2;
	cout << dronaLivrare2 << endl;
	DronaLivrare dronaLivrare3 = dronaLivrare2;
	DronaLivrare dronaLivrare4;
	dronaLivrare4 = dronaLivrare2;

	//char x;
	//cin >> ws;
	//cin.get(x);
	//char nume[31];
	//cin >> ws;
	//cin.getline(nume, 30);
	//cout << nume << endl;
	//cout << x << endl;

	ofstream f("drona.txt");
	f << dronaLivrare2;
	f.close();

	ifstream g("drona.txt");
	DronaLivrare dronaLivrare5;
	g >> dronaLivrare5;
	g.close();


	ofstream f1("fisier.bin", ios::out | ios::binary);
	int x = 5;
	float y = 3.5;
	string s = "Ion Popescu";
	f1.write((char*)&x, sizeof(x));
	f1.write((char*)&y, sizeof(y));
	int length = s.length();
	f1.write((char*)&length, sizeof(length));
	f1.write(s.c_str(), length + 1);
	f1.close();

	ifstream g1("fisier.bin", ios::in | ios::binary);
	x = 0;
	y = 0;
	s = "";
	g1.read((char*)&x, sizeof(x));
	g1.read((char*)&y, sizeof(y));
	length = 0;
	g1.read((char*)&length, sizeof(length));
	char* sir = new char[length + 1];
	g1.read(sir, length + 1);
	s = sir;
	delete[] sir;
	g1.close();
	cout << endl << x << " " << y << " " << s << endl;

	cout << "sfarsit main" << endl;
}