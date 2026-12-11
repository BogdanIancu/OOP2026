#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class Vacanta
{
private:
	string destinatie;
	string cazare;
	int numarNopti = 0;
	float pretDeBaza = 0;
	float* preturiServiciiExtra = nullptr;
	int nrServiciiExtra = 0;
	const int idRezervare;
	static string sezon;
public:
	Vacanta() : idRezervare(0)
	{
		destinatie = "N/A";
		cazare = "N/A";
	}

	Vacanta(int idRezervare, string destinatie, string cazare) : idRezervare(idRezervare)
	{
		this->destinatie = destinatie;
		this->cazare = cazare;
	}

	Vacanta(int idRezervare, const float* preturiServicii, int nrServicii) :idRezervare(idRezervare)
	{
		if (preturiServicii != nullptr && nrServicii > 0)
		{
			this->nrServiciiExtra = nrServicii;
			this->preturiServiciiExtra = new float[nrServicii];
			for (int i = 0; i < nrServicii; i++)
			{
				this->preturiServiciiExtra[i] = preturiServicii[i];
			}
		}
	}

	Vacanta(const Vacanta& v) : idRezervare(v.idRezervare)
	{
		this->destinatie = v.destinatie;
		this->cazare = v.cazare;
		this->numarNopti = v.numarNopti;
		this->pretDeBaza = v.pretDeBaza;
		if (v.preturiServiciiExtra != nullptr && v.nrServiciiExtra > 0)
		{
			this->nrServiciiExtra = v.nrServiciiExtra;
			this->preturiServiciiExtra = new float[v.nrServiciiExtra];
			for (int i = 0; i < v.nrServiciiExtra; i++)
			{
				this->preturiServiciiExtra[i] = v.preturiServiciiExtra[i];
			}
		}
	}

	virtual ~Vacanta()
	{
		delete[] preturiServiciiExtra;
	}

	Vacanta& operator=(const Vacanta& v)
	{
		if (this != &v)
		{
			delete[] this->preturiServiciiExtra;

			this->destinatie = v.destinatie;
			this->cazare = v.cazare;
			this->numarNopti = v.numarNopti;
			this->pretDeBaza = v.pretDeBaza;
			if (v.preturiServiciiExtra != nullptr && v.nrServiciiExtra > 0)
			{
				this->nrServiciiExtra = v.nrServiciiExtra;
				this->preturiServiciiExtra = new float[v.nrServiciiExtra];
				for (int i = 0; i < v.nrServiciiExtra; i++)
				{
					this->preturiServiciiExtra[i] = v.preturiServiciiExtra[i];
				}
			}
			else
			{
				this->nrServiciiExtra = 0;
				this->preturiServiciiExtra = nullptr;
			}
		}
		return *this;
	}

	int getNumarNopti()
	{
		return numarNopti;
	}

	void setNumarNopti(int numarNopti)
	{
		if (numarNopti > 0 && numarNopti < 30)
		{
			this->numarNopti = numarNopti;
		}
	}

	float getPretDeBaza() const
	{
		return pretDeBaza;
	}

	int getNrServiciiExtra()
	{
		return nrServiciiExtra;
	}

	float* getPreturiServiciiExtra()
	{
		if (preturiServiciiExtra != nullptr)
		{
			float* copie = new float[nrServiciiExtra];
			for (int i = 0; i < nrServiciiExtra; i++)
			{
				copie[i] = preturiServiciiExtra[i];
			}
			return copie;
		}
		return nullptr;
	}

	float getPreturiServiciiExtra(int index)
	{
		if (index >= 0 && index < nrServiciiExtra && preturiServiciiExtra != nullptr)
			return preturiServiciiExtra[index];
		else return 0;
	}

	void setPreturiServiciiExtra(const float* servicii, int nr)
	{
		if (servicii != nullptr && nr > 0)
		{
			delete[]preturiServiciiExtra;
			this->nrServiciiExtra = nr;
			this->preturiServiciiExtra = new float[nr];
			for (int i = 0; i < nr; i++)
			{
				this->preturiServiciiExtra[i] = servicii[i];
			}
		}
	}

	static string getSezon()
	{
		return sezon;
	}

	static void setSezon(string sezon)
	{
		Vacanta::sezon = sezon;
	}

	static int calculNrTotalNoptiCazare(Vacanta* vacante, int nrVacante)
	{
		int sum = 0;
		if (vacante != nullptr && nrVacante > 0)
		{
			for (int i = 0; i <= nrVacante - 1; i++)
			{
				sum = sum + vacante[i].numarNopti;
			}
		}
		return sum;
	}

	float& operator[](int index)
	{
		if (preturiServiciiExtra == nullptr)
		{
			throw 404;
		}

		if (index >= 0 && index < nrServiciiExtra)
		{
			return preturiServiciiExtra[index];
		}
		else
		{
			throw exception("Index invalid");
		}
	}

	void serializare() {
		ofstream f("vacanta.bin", ios::binary);
		int len = destinatie.length();
		f.write((char*)&len, sizeof(len));
		f.write(destinatie.c_str(), len + 1);
		len = cazare.length();
		f.write((char*)&len, sizeof(len));
		f.write(cazare.c_str(), len + 1);
		f.write((char*)&numarNopti, sizeof(numarNopti));
		f.write((char*)&pretDeBaza, sizeof(pretDeBaza));
		f.write((char*)&nrServiciiExtra, sizeof(nrServiciiExtra));
		if (preturiServiciiExtra != nullptr) {
			for (int i = 0; i < nrServiciiExtra; i++) {
				f.write((char*)&preturiServiciiExtra[i], sizeof(preturiServiciiExtra[i]));
			}
		}
		f.close();
	}

	void deserializare() {
		ifstream f("vacanta.bin", ios::binary);
		int len = 0;
		f.read((char*)&len, sizeof(len));
		char* buffer = new char[len + 1];
		f.read(buffer, len + 1);
		destinatie = buffer;
		delete[] buffer;
		len = 0;
		f.read((char*)&len, sizeof(len));
		buffer = new char[len + 1];
		f.read(buffer, len + 1);
		cazare = buffer;
		delete[] buffer;
		buffer = nullptr;
		f.read((char*)&numarNopti, sizeof(numarNopti));
		f.read((char*)&pretDeBaza, sizeof(pretDeBaza));
		f.read((char*)&nrServiciiExtra, sizeof(nrServiciiExtra));
		delete[] preturiServiciiExtra;
		if (nrServiciiExtra > 0) {
			preturiServiciiExtra = new float[nrServiciiExtra];
			for (int i = 0; i < nrServiciiExtra; i++) {
				f.read((char*)&preturiServiciiExtra[i], sizeof(preturiServiciiExtra[i]));
			}
		}
		else {
			nrServiciiExtra = 0;
			preturiServiciiExtra = nullptr;
		}
		f.close();
	}

	virtual double pretTotal() {
		double suma = 0;
		suma += pretDeBaza;
		if (preturiServiciiExtra != nullptr) {
			for (int i = 0; i < nrServiciiExtra; i++) {
				suma += preturiServiciiExtra[i];
			}
		}
		return suma;
	}

	friend ostream& operator<<(ostream& out, Vacanta v);
	friend istream& operator>>(istream& in, Vacanta& v);
	friend ofstream& operator<<(ofstream& out, Vacanta v);
	friend ifstream& operator>>(ifstream& f, Vacanta& v);

};
string Vacanta::sezon = "Iarna 2026";

ostream& operator<<(ostream& out, Vacanta v)
{
	out << "ID Rezervare: " << v.idRezervare << endl;
	out << "Destinatie: " << v.destinatie << endl;
	out << "Cazare: " << v.cazare << endl;
	out << "Nr. nopti: " << v.numarNopti << endl;
	out << "Pret de baza: " << v.pretDeBaza << endl;
	out << "Nr. servicii extra: " << v.nrServiciiExtra << endl;
	out << "Preturi servicii extra: ";
	for (int i = 0; i < v.nrServiciiExtra; i++)
	{
		out << v.preturiServiciiExtra[i] << " ";
	}
	out << endl;
	return out;
}

ofstream& operator<<(ofstream& f, Vacanta v)
{
	if (f.is_open())
	{
		f << v.destinatie << endl;
		f << v.cazare << endl;
		f << v.numarNopti << endl;
		f << v.pretDeBaza << endl;
		f << v.nrServiciiExtra << endl;
		for (int i = 0; i < v.nrServiciiExtra; i++)
		{
			f << v.preturiServiciiExtra[i] << endl;
		}
	}
	return f;
}

istream& operator>>(istream& in, Vacanta& v)
{
	cout << "Destinatie: ";
	in >> ws;
	getline(in, v.destinatie);
	cout << "Cazare: ";
	getline(in, v.cazare);
	cout << "Nr. nopti: ";
	in >> v.numarNopti;
	cout << "Pret de baza: ";
	in >> v.pretDeBaza;
	cout << "Nr. Servicii extra: ";
	in >> v.nrServiciiExtra;
	delete[] v.preturiServiciiExtra;
	if (v.nrServiciiExtra > 0)
	{
		cout << "Preturi servicii extra: ";
		v.preturiServiciiExtra = new float[v.nrServiciiExtra];
		for (int i = 0; i < v.nrServiciiExtra; i++)
		{
			in >> v.preturiServiciiExtra[i];
		}
	}
	else
	{
		v.nrServiciiExtra = 0;
		v.preturiServiciiExtra = nullptr;
	}
	return in;
}

ifstream& operator>>(ifstream& f, Vacanta& v)
{
	if (f.is_open())
	{
		getline(f, v.destinatie);
		getline(f, v.cazare);
		f >> v.numarNopti;
		f >> v.pretDeBaza;
		f >> v.nrServiciiExtra;
		delete[] v.preturiServiciiExtra;
		if (v.nrServiciiExtra > 0)
		{
			v.preturiServiciiExtra = new float[v.nrServiciiExtra];
			for (int i = 0; i < v.nrServiciiExtra; i++)
			{
				f >> v.preturiServiciiExtra[i];
			}
		}
		else
		{
			v.nrServiciiExtra = 0;
			v.preturiServiciiExtra = nullptr;
		}
	}
	return f;
}

class VacantaAllInclusive :public Vacanta {
private:
	int nrStele = 0;
	char* tipCamera = nullptr;

public:

	VacantaAllInclusive()
	{
	}

	VacantaAllInclusive(int idRezervare, string destinatie, string cazare, int nrStele) :
		Vacanta(idRezervare, destinatie, cazare)
	{
		this->nrStele = nrStele;
	}

	void setTipCamera(const char* tipCamera)
	{
		if (tipCamera != nullptr)
		{
			delete[] this->tipCamera;
			this->tipCamera = new char[strlen(tipCamera) + 1];
			strcpy_s(this->tipCamera, strlen(tipCamera) + 1, tipCamera);
		}
	}

	string getTipCamera()
	{
		if (tipCamera != nullptr)
		{
			return tipCamera;
		}
		else
		{
			return "";
		}
	}

	VacantaAllInclusive(const VacantaAllInclusive& v) : Vacanta(v)
	{
		this->nrStele = v.nrStele;
		this->setTipCamera(v.tipCamera);
	}

	~VacantaAllInclusive()
	{
		delete[] tipCamera;
	}

	VacantaAllInclusive& operator=(const VacantaAllInclusive& v)
	{
		if (this != &v)
		{
			Vacanta::operator=(v);
			this->nrStele = v.nrStele;
			if (v.tipCamera != nullptr)
			{
				this->setTipCamera(v.tipCamera);
			}
			else
			{
				delete[] this->tipCamera;
				this->tipCamera = nullptr;
			}
		}
		return *this;
	}

	double pretTotal() override {
		return 0.9 * Vacanta::pretTotal();
	}

	friend ostream& operator<<(ostream& out, const VacantaAllInclusive& v);
	friend istream& operator>>(istream& in, VacantaAllInclusive& v);

};

ostream& operator<<(ostream& out, const VacantaAllInclusive& v)
{
	out << (Vacanta)v;
	out << "Nr. stele: " << v.nrStele << endl;
	out << "Tip camera: ";
	if (v.tipCamera != nullptr)
	{
		out << v.tipCamera << endl;
	}
	return out;
}

istream& operator>>(istream& in, VacantaAllInclusive& v)
{
	in >> (Vacanta&)v;
	cout << "Nr. stele: ";
	in >> v.nrStele;
	cout << "Tip camera: ";
	in >> ws;
	char camera[100];
	in.getline(camera, 99);
	delete[] v.tipCamera;
	v.tipCamera = new char[strlen(camera) + 1];
	strcpy_s(v.tipCamera, strlen(camera) + 1, camera);
	return in;
}

int main()
{
	Vacanta v1;
	Vacanta v2(2, "Roma", "Hotel Intercontinental");
	Vacanta v3(v2);
	Vacanta v4 = v2;
	v4.setNumarNopti(4);
	cout << v4.getNumarNopti() << endl;
	cout << Vacanta::getSezon() << endl;
	v1.setSezon("Vara 2027");
	cout << v2.getSezon() << endl;
	Vacanta vacante[]{ v1, v2, v4 };
	cout << Vacanta::calculNrTotalNoptiCazare(vacante, 3);
	cout << endl;

	float vector[]{ 4,5,6 };
	Vacanta v5(23, vector, 3);
	vector[0] = 99;
	int nr = v5.getNrServiciiExtra();
	float* preturi = v5.getPreturiServiciiExtra();
	for (int i = 0; i < nr; i++)
	{
		cout << preturi[i] << " ";
	}
	cout << endl;
	delete[] preturi;
	preturi = nullptr;
	cout << v5.getPreturiServiciiExtra(1) << endl;
	v2.setPreturiServiciiExtra(vector, 3);
	for (int i = 0; i < v2.getNrServiciiExtra(); i++)
	{
		cout << v2.getPreturiServiciiExtra(i) << " ";
	}
	cout << endl;

	Vacanta v6(v5);
	Vacanta v7 = v5;
	v1 = v2 = v5;


	VacantaAllInclusive va1;
	VacantaAllInclusive va2(123, "Egipt", "Hurghada", 4);
	va2.setTipCamera("Double");
	cout << va2.getTipCamera() << endl;
	v1 = va1;

	VacantaAllInclusive va3 = va2;
	VacantaAllInclusive va4;
	va4 = va2;

	try
	{
		v2[1] = 7;
		cout << v2[1] << endl;
		cout << va2[1] << endl;
	}
	catch (const exception& e)
	{
		cout << e.what() << endl;
	}
	catch (int cod)
	{
		cout << cod << endl;
	}
	catch (...)
	{
		cout << "eroare" << endl;
	}

	//cin >> v2;
	//cout << v2 << endl;
	//cin >> va2;
	//cout << va2 << endl;

	ofstream f("Vacanta.txt");
	f << v3;
	f.close();

	ifstream g;
	g.open("Vacanta.txt");
	Vacanta v8;
	g >> v8;
	g.close();

	cout << v8;

	v4.setPreturiServiciiExtra(vector, 3);
	v4.serializare();

	Vacanta v9;
	v9.deserializare();

	cout << v4.pretTotal() << endl;
	va2.setPreturiServiciiExtra(vector, 3);
	cout << va2.pretTotal() << endl;

	Vacanta* pv = new VacantaAllInclusive(va2);
	cout << pv->pretTotal() << endl;

	delete pv;
	pv = nullptr;

	cout << endl << sizeof(v4) << endl;
}