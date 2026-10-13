#include<iostream>
#include<string>

using namespace std;

//Clasa cu vector alocat dinamic si destructor

class Biblioteca {
private:
	const int id;
	string denumire;
	string oras;
	int nrCarti;
	int* nrPagini;
public:
	static int nrBiblioteci;

	Biblioteca() :id(++nrBiblioteci) {
		this->denumire = "Biblioteca de cartier";
		this->oras = "Bucuresti";
		this->nrCarti = 0;
		this->nrPagini = nullptr;
	}

	Biblioteca(string denumire, string oras, int nrCarti, int* nrPagini) :id(++nrBiblioteci) {
		this->denumire = denumire;
		this->oras = oras;
		if (nrCarti > 0 && nrPagini != nullptr) {
			this->nrCarti = nrCarti;
			this->nrPagini = new int[nrCarti];
			for (int i = 0; i < nrCarti; i++) {
				this->nrPagini[i] = nrPagini[i];
			}
		}
		else {
			this->nrCarti = 0;
			this->nrPagini = nullptr;
		}
	}

	int totalPagini() {
		int total = 0;
		for (int i = 0; i < this->nrCarti; i++) {
			total += this->nrPagini[i];
		}
		return total;
	}

	int nrCartiGroase(int pragPagini) {
		int contor = 0;
		for (int i = 0; i < this->nrCarti; i++) {
			if (this->nrPagini[i] > pragPagini) {
				contor++;
			}
		}
		return contor;
	}

	void adaugaCarte(int pagini) {
		int* copie = new int[this->nrCarti + 1];
		for (int i = 0; i < this->nrCarti; i++) {
			copie[i] = this->nrPagini[i];
		}
		copie[this->nrCarti] = pagini;

		if (this->nrPagini != nullptr) {
			delete[] this->nrPagini;
		}
		this->nrPagini = copie;
		this->nrCarti++;
	}

	void afisare() {
		cout << endl << "-------------------------";
		cout << endl << "Id: " << this->id;
		cout << endl << "Denumire: " << this->denumire;
		cout << endl << "Oras: " << this->oras;
		cout << endl << "Nr. carti: " << this->nrCarti;
		if (this->nrCarti > 0) {
			cout << endl << "Pagini: ";
			for (int i = 0; i < this->nrCarti; i++) {
				cout << this->nrPagini[i] << " ";
			}
			cout << endl << "Total pagini: " << this->totalPagini();
		}
	}

	~Biblioteca() {
		cout << endl << "Destructor pentru " << this->denumire;
		if (this->nrPagini != nullptr) {
			delete[] this->nrPagini;
			this->nrPagini = nullptr;
		}
	}
};

int Biblioteca::nrBiblioteci = 0;

int main() {
	Biblioteca b1;
	b1.afisare();

	b1.adaugaCarte(250);
	b1.adaugaCarte(410);
	b1.afisare();

	int pagini[] = { 120, 560, 300, 95, 780 };
	Biblioteca b2("Biblioteca Nationala", "Bucuresti", 5, pagini);
	b2.afisare();

	cout << endl << "Carti cu peste 300 de pagini: " << b2.nrCartiGroase(300);

	Biblioteca* b3 = new Biblioteca("Biblioteca Judeteana", "Slatina", 0, nullptr);
	b3->adaugaCarte(200);
	b3->afisare();

	//un vector de obiecte create cu constructorul fara parametri
	Biblioteca biblioteciMici[2];
	for (int i = 0; i < 2; i++) {
		biblioteciMici[i].adaugaCarte(100 * (i + 1));
		biblioteciMici[i].afisare();
	}

	delete b3;

	cout << endl << "Numar biblioteci: " << Biblioteca::nrBiblioteci;

	return 0;
}
