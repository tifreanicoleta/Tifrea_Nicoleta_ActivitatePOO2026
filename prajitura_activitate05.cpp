#include<iostream>
#include<string>
#include<fstream>

using namespace std;

class ExceptieCustom : public exception
{
public:
	ExceptieCustom(const char* mesaj) :exception(mesaj) {}
};

class Cofetarie {
private:
	string nume;
	string oras;
public:
	Cofetarie(string nume = "N/A", string oras = "Bucuresti") : nume(nume), oras(oras) {}

	string getNume() const {
		return this->nume;
	}

	string getOras() const {
		return this->oras;
	}

	void setNume(string nume) {
		this->nume = nume;
	}

	void setOras(string oras) {
		this->oras = oras;
	}
};

class Prajitura {
protected:
	const int id;
	string denumire;
	float pret;
public:
	static const float PRET_MINIM;
	Prajitura() :id(0), denumire("Tiramisu"), pret(25) {}

	Prajitura(int idP, string denumireP, float pretP) :id(idP), denumire(denumireP), pret(pretP) {
		if (pret < PRET_MINIM) {
			throw ExceptieCustom("Pretul este prea mic!");
		}
	}

	virtual void afisare() {
		cout << endl << "Id: " << this->id;
		cout << endl << "Denumire: " << this->denumire;
		cout << endl << "Pret: " << this->pret;
	}

	~Prajitura() {}

	virtual int getNrCalorii() = 0;
};

const float Prajitura::PRET_MINIM = 1;

class PrajituraVegana : public Prajitura {
private:
	int nrCalorii;
	Cofetarie cofetarie;
public:
	PrajituraVegana() : Prajitura(), nrCalorii(200), cofetarie() {}

	PrajituraVegana(int id, string denumire, float pret, int nrCalorii, string numeCofetarie, string orasCofetarie)
		: Prajitura(id, denumire, pret), nrCalorii(nrCalorii), cofetarie(numeCofetarie, orasCofetarie) {}

	void afisare() override {
		this->Prajitura::afisare();
		cout << endl << "Calorii: " << this->nrCalorii;
		cout << endl << "Cofetarie: " << this->cofetarie.getNume();
		cout << endl << "Oras: " << this->cofetarie.getOras();
	}

	int getNrCalorii() {
		return this->nrCalorii;
	}

	PrajituraVegana& operator=(const PrajituraVegana& alta) {
		if (this != &alta) {
			this->denumire = alta.denumire;
			this->pret = alta.pret;
			this->nrCalorii = alta.nrCalorii;
			this->cofetarie.setNume(alta.cofetarie.getNume());
			this->cofetarie.setOras(alta.cofetarie.getOras());
		}
		return *this;
	}

	friend ofstream& operator<<(ofstream& fout, const PrajituraVegana& p) {
		fout << p.id << " " << p.denumire << " " << p.pret
			<< " " << p.nrCalorii << " " << p.cofetarie.getNume()
			<< " " << p.cofetarie.getOras() << endl;
		return fout;
	}

	friend ifstream& operator>>(ifstream& fin, PrajituraVegana& p) {
		int id;
		string denumire;
		float pret;
		int nrCalorii;
		string numeCofetarie;
		string orasCofetarie;

		if (fin >> id >> denumire >> pret >> nrCalorii >> numeCofetarie >> orasCofetarie) {
			PrajituraVegana copie(id, denumire, pret, nrCalorii, numeCofetarie, orasCofetarie);
			p = copie;
		}
		return fin;
	}
};

int main() {
	PrajituraVegana p1(1, "Tiramisu", 25, 254, "Dulce", "Bucuresti");
	PrajituraVegana p2(2, "Albinuta", 20, 310, "Sweet", "Cluj");
	PrajituraVegana p3(3, "Amandina", 18, 350, "Tort", "Brasov");

	ofstream fout("prajituri.txt");
	if (!fout.is_open()) {
		throw ExceptieCustom("Nu s-a putut deschide fisierul pentru scriere.");
	}
	fout << p1 << p2 << p3;
	fout.close();

	ifstream fin("prajituri.txt");
	if (!fin.is_open()) {
		throw ExceptieCustom("Nu s-a putut deschide fisierul pentru citire.");
	}

	PrajituraVegana prajituraCitita;
	cout << endl << endl << "Citite din fisier:";
	while (fin >> prajituraCitita) {
		prajituraCitita.afisare();
		cout << endl;
	}
	fin.close();

	return 0;
}