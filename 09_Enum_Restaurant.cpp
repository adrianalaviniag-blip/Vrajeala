#include<iostream>
#include<string>

using namespace std;

//Enumerari folosite ca atribute

enum TipBucatarie { ROMANEASCA = 1, ITALIANA = 2, ASIATICA = 3 };
enum Stele { O_STEA = 1, DOUA_STELE = 2, TREI_STELE = 3 };

class Restaurant {
private:
	const int id;
	string nume;
	TipBucatarie tip;
	Stele stele;
	int nrMese;
	int* locuriPeMasa;
public:
	static int nrRestaurante;

	Restaurant() :id(++nrRestaurante) {
		this->nume = "Bistro";
		this->tip = ROMANEASCA;
		this->stele = O_STEA;
		this->nrMese = 0;
		this->locuriPeMasa = nullptr;
	}

	Restaurant(string nume, TipBucatarie tip, Stele stele, int nrMese, int* locuriPeMasa) :id(++nrRestaurante) {
		this->nume = nume;
		this->tip = tip;
		this->stele = stele;
		this->nrMese = nrMese;
		this->locuriPeMasa = new int[nrMese];
		for (int i = 0; i < nrMese; i++) {
			this->locuriPeMasa[i] = locuriPeMasa[i];
		}
	}

	string getTipText() {
		switch (this->tip) {
		case ROMANEASCA:
			return "Romaneasca";
		case ITALIANA:
			return "Italiana";
		case ASIATICA:
			return "Asiatica";
		default:
			return "Necunoscut";
		}
	}

	TipBucatarie getTip() {
		return this->tip;
	}

	void setTip(TipBucatarie tipNou) {
		this->tip = tipNou;
	}

	void cresteStele() {
		if (this->stele < TREI_STELE) {
			this->stele = (Stele)(this->stele + 1);
		}
	}

	int capacitateTotala() {
		int total = 0;
		for (int i = 0; i < this->nrMese; i++) {
			total += this->locuriPeMasa[i];
		}
		return total;
	}

	void afisare() {
		cout << endl << "-------------------------";
		cout << endl << "Id: " << this->id;
		cout << endl << "Nume: " << this->nume;
		cout << endl << "Bucatarie: " << this->getTipText();
		cout << endl << "Stele: ";
		for (int i = 0; i < this->stele; i++) {
			cout << "*";
		}
		cout << endl << "Capacitate: " << this->capacitateTotala() << " locuri";
	}

	~Restaurant() {
		if (this->locuriPeMasa != nullptr) {
			delete[] this->locuriPeMasa;
		}
	}
};

int Restaurant::nrRestaurante = 0;

int main() {
	Restaurant r1;
	r1.afisare();

	int locuri[] = { 4, 4, 2, 6, 8 };
	Restaurant r2("La Mama", ROMANEASCA, DOUA_STELE, 5, locuri);
	r2.afisare();

	int locuri2[] = { 2, 2, 4 };
	Restaurant r3("Trattoria", ITALIANA, O_STEA, 3, locuri2);
	r3.cresteStele();
	r3.cresteStele();
	r3.cresteStele(); //nu trece de 3 stele
	r3.afisare();

	r1.setTip(ASIATICA);
	r1.afisare();

	if (r3.getTip() == ITALIANA) {
		cout << endl << "Restaurantul " << r3.getTipText() << " are paste!";
	}

	//conversie de la int la enum
	int optiune = 3;
	TipBucatarie tipAles = (TipBucatarie)optiune;
	cout << endl << "Ai ales bucataria cu codul " << tipAles;

	cout << endl << "Numar restaurante: " << Restaurant::nrRestaurante;

	return 0;
}
