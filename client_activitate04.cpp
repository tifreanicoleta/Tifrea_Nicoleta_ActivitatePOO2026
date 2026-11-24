#include<iostream>
#include<string>

using namespace std;

class ExceptieCustom : public exception
{
public:
	ExceptieCustom(const char* mesaj) :exception(mesaj) {}
};

class Client {
private:
	const int idClient;
	string nume;
	float bugetClient;
public:
	static const float BUGET_MINIM;
	Client() :idClient(0), nume("Fara nume"), bugetClient(100) {}

	Client(int id, string numeC, float buget) :idClient(id), nume(numeC), bugetClient(buget) {
		if (bugetClient < BUGET_MINIM) {
			throw ExceptieCustom("Bugetul este prea mic!");
		}
	}

	virtual void afisare() {
		cout << endl << "Id client: " << this->idClient;
		cout << endl << "Nume: " << this->nume;
		cout << endl << "Buget: " << this->bugetClient;
	}

	~Client() {}

	virtual float getDiscount() = 0;
};

const float Client::BUGET_MINIM = 1;

class ClientFidel : public Client {
private:
	float discount;
public:
	ClientFidel() :Client(), discount(10) {}

	ClientFidel(int id, string nume, float buget, float discount) :Client(id, nume, buget), discount(discount) {}

	void afisare() {
		this->Client::afisare();
		cout << endl << "Discount: " << this->discount;
	}

	float getDiscount() {
		return this->discount;
	}
};

void main() {
	Client* vectorClienti[3];

	vectorClienti[0] = new ClientFidel(1, "Popescu Maria", 250, 10);
	vectorClienti[1] = new ClientFidel(2, "Avram Avramescu", 520, 15);
	vectorClienti[2] = new ClientFidel(3, "Popescu Adriana", 758, 20);

	for (int i = 0; i < 3; i++) {
		vectorClienti[i]->afisare();
		delete vectorClienti[i];
	}
}