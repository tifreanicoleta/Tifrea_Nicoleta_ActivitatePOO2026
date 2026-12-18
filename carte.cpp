#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <stdio.h>


using namespace std;

class Carte {
private:
	char* titlu;
	char* autor;
	int anPublicatie;
	int nrPagini;
	float pret;
	int nrRecenzii;
	float* noteRecenzii;
	bool esteDisponibila;

public:

	// constrcutor default

	Carte() {
		this->titlu = nullptr;
		this->autor = nullptr;
		this->anPublicatie = 0;
		this->nrPagini = 0;
		this->pret = 0;
		this->nrRecenzii = 0;
		this->noteRecenzii = nullptr;
		this->esteDisponibila = true;
	}

	// constructructor cu parametrii

	Carte(const char* titlu, const char* autor, int anPublicatie, int nrPagini, float pret, int nrRecenzii, float* noteRecenzii, bool esteDisponibila) {

		if (titlu != nullptr) {
			this->titlu = new char[strlen(titlu) + 1];
			strcpy(this->titlu, titlu);
		}
		else {
			this->titlu = nullptr;
		}

		if (autor != nullptr) {
			this->autor = new char[strlen(autor) + 1];
			strcpy(this->autor, autor);
		}
		else {
			this->autor = nullptr;
		}

		this->anPublicatie = anPublicatie;
		this->nrPagini = nrPagini;
		this->pret = pret;
		
		if (nrRecenzii > 0 && noteRecenzii != nullptr) {
			this->nrRecenzii = nrRecenzii;
			this->noteRecenzii = new float[nrRecenzii];
			for (int i = 0; i < nrRecenzii; i++) {
				this->noteRecenzii[i] = noteRecenzii[i];
			}
		}
		else {
			this->nrRecenzii = 0;
			this->noteRecenzii = nullptr;
		}

		this->esteDisponibila = esteDisponibila;
	
	}

	// constructorul de copiere

	Carte(const Carte& copie) {
		if(copie.titlu != nullptr){
			this->titlu = new char[strlen(copie.titlu) + 1];
			strcpy(this->titlu, copie.titlu);
		}
		else {
			this->titlu = nullptr;
		}

		if (copie.autor != nullptr) {
			this->autor = new char[strlen(copie.autor) + 1];
			strcpy(this->autor, copie.autor);
		}
		else {
			this->autor = nullptr;
		}

		this->anPublicatie = copie.anPublicatie;
		this->nrPagini = copie.nrPagini;
		this->pret = copie.pret;

		if (copie.nrRecenzii > 0 && copie.noteRecenzii != nullptr) {
			this->nrRecenzii = copie.nrRecenzii;
			this->noteRecenzii = new float[copie.nrRecenzii];
			for (int i = 0; i < copie.nrRecenzii; i++) {
				this->noteRecenzii[i] = copie.noteRecenzii[i];
			}
		}
		else {
			this->nrRecenzii = 0;
			this->noteRecenzii = nullptr;
		}

		this->esteDisponibila = copie.esteDisponibila;
	}

	// operator =

	void operator=(const Carte& copie) {
		if (this != &copie) {

			if (this->titlu != nullptr) {
				delete[] this->titlu;
			}

			if (this->autor != nullptr) {
				delete[] this->autor;
			}
			
			if (this->noteRecenzii != nullptr) {
				delete[] noteRecenzii;
			}

			if (copie.titlu != nullptr) {
				this->titlu = new char[strlen(copie.titlu) + 1];
				strcpy(this->titlu, copie.titlu);
			}
			else {
				this->titlu = nullptr;
			}

			if (copie.autor != nullptr) {
				this->autor = new char[strlen(copie.autor) + 1];
				strcpy(this->autor, copie.autor);
			}
			else {
				this->autor = nullptr;
			}

			this->anPublicatie = copie.anPublicatie;
			this->nrPagini = copie.nrPagini;
			this->pret = copie.pret;

			if (copie.nrRecenzii > 0 && copie.noteRecenzii != nullptr) {
				this->nrRecenzii = copie.nrRecenzii;
				this->noteRecenzii = new float[copie.nrRecenzii];
				for (int i = 0; i < copie.nrRecenzii; i++) {
					this->noteRecenzii[i] = copie.noteRecenzii[i];
				}
			}
			else {
				this->nrRecenzii = 0;
				this->noteRecenzii = nullptr;
			}

			this->esteDisponibila = copie.esteDisponibila;

		
		}
	}

	bool operator==(const Carte& c) {
		return this->pret == c.pret;
	}

	void operator+=(float suma) {
		if (suma > 0) {
			this->pret += suma;
		}
	}
	void operator-=(float diferenta) {
		if (diferenta > 0 && this->pret - diferenta >= 0) {
			this->pret -= diferenta;
		}

	}

	bool operator>(const Carte& c) {
		return this->nrPagini > c.nrPagini;
	}
	// destructor 

	~Carte() {
		if (this->titlu != nullptr) {
			delete[] this->titlu;
		}
		if (this->autor != nullptr) delete[] this->autor;
		if (this->noteRecenzii != nullptr) delete[] this->noteRecenzii;
		cout << "S-a apelat destructorul" << endl;
	}

	friend ostream& operator<<(ostream& out, const Carte& c);
};

ostream& operator<<(ostream& out, const Carte& c) {
	if (c.titlu != nullptr) {
		out << "Titlu: " << c.titlu << endl;
	}
	else {
		out << "Titlul nu a fost gasit!"<<endl;
	}
	if (c.autor != nullptr) {
		out << "Autor: " << c.autor << endl;
	}
	else {
		out << "Autorul nu poate fi gasit" << endl;
	}
	out << "An publicatie: " << c.anPublicatie << endl;
	out << "Numar pagini: " << c.nrPagini << endl;
	out << "Pret: " << c.pret<<endl;
	
	if (c.nrRecenzii > 0 && c.noteRecenzii != nullptr) {
		out << "Numar recenzii: " << c.nrRecenzii<<endl;
		out << "Note recenzii: ";
		for (int i = 0; i < c.nrRecenzii; i++) {
			out << c.noteRecenzii[i] << " ";
		}
		out << endl;
	}
	else {
		out << "Cartea cautata nu are recenzii! " << endl;
	}

	if (c.esteDisponibila == true) {
		out << "Disponibila: Da" << endl;
	}
	else {
		out << "Disponibila: Nu" << endl;
	}




	return out;
}

void main() {

	cout << "Constructor default: \n" << endl << endl;
	Carte c1;
	cout << c1 <<endl;

	cout << "Constructor cu parametrii: \n" << endl << endl;

	int numarRecenzii = 3;
	float recenzii[] = { 4.5, 8.52, 7.54 };

	Carte c2("Moara cu Noroc", "Ioan Slavici", 1900, 150, 45.0f, numarRecenzii, recenzii, true);
	cout << c2;

	cout << "Constructor de copiere: " << endl << endl;

	Carte c3 = c2;
	cout << c3 << endl;

	cout << "Operator = " << endl << endl;
	c2 = c1;
	cout << c2 << endl;

	cout << "Operatorul ==" << endl;

	if (c2 == c3) {
		cout << "Cartile au acelasi pret" << endl;
	}
	else {
		cout << "Cartine nu au acelasi pret" << endl;
	}

	cout << "\n Operator +=" << endl;

	c2 += 5;
	cout << c2 << endl;

	cout << "Operator -=" << endl;
	c2 -= 5;
	cout << c2<<endl<<endl;

	if (c3 > c2) {
		cout<< "Are mai multe pagini"<<endl;
	}
	else {
		cout << "Are mai putine pagini" << endl;
	}

}