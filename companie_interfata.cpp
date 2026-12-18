#include<iostream>
#include<string>

using namespace std;

class ExceptieCustom : public exception
{
public:
	ExceptieCustom(const char* mesaj) :exception(mesaj) {}
};

class CalculInterface {
public:
	virtual float adunare(float a, float b) = 0;
	virtual float scadere(float a, float b) = 0;
	virtual float inmultire(float a, float b) = 0;
	virtual float impartire(float a, float b) = 0;
};

class CalculCompanie : public CalculInterface {
public:
	float adunare(float a, float b) {
		return a + b;
	}

	float scadere(float a, float b) {
		return a - b;
	}

	float inmultire(float a, float b) {
		return a * b;
	}

	float impartire(float a, float b) {
		if (b != 0) {
			return a / b;
		}
		else {
			throw ExceptieCustom("Nu putem avea impartire la 0!");
		}
	}
};

class Companie {
private:
	const int idCompanie;
	string numeCompanie;
	float cifraAfaceri;
public:
	Companie() :idCompanie(0), numeCompanie("N/A"), cifraAfaceri(1000) {}

	Companie(int id, string nume, float cifra) :idCompanie(id), numeCompanie(nume), cifraAfaceri(cifra) {
		if (cifraAfaceri < 0) {
			throw ExceptieCustom("Cifra de afaceri nu poate fi negativa!");
		}
	}

	void afisare() {
		cout << endl << "Id: " << this->idCompanie;
		cout << endl << "Companie: " << this->numeCompanie;
		cout << endl << "Cifra afaceri: " << this->cifraAfaceri;
	}
};

void main() {
	Companie c1(1, "Tesla", 50000);
	c1.afisare();

	CalculInterface* calc = new CalculCompanie();
	cout << endl << calc->adunare(50000, 15000);
	delete calc;
}