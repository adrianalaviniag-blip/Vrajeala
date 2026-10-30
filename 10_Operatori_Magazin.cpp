#include<iostream>
#include<string>

using namespace std;

//Supraincarcarea operatorilor: +=, -=, <, ==, !

class Magazin {
private:
	const int id;
	string denumire;
	float incasari;
	int nrRaioane;
	int* produsePeRaion;
public:
	static int nrMagazine;

	Magazin() :id(++nrMagazine) {
		this->denumire = "Magazin mixt";
		this->incasari = 0;
		this->nrRaioane = 0;
		this->produsePeRaion = nullptr;
	}

	Magazin(string denumire, float incasari, int nrRaioane, int* produsePeRaion) :id(++nrMagazine) {
		this->denumire = denumire;
		this->incasari = incasari;
		this->nrRaioane = nrRaioane;
		this->produsePeRaion = new int[nrRaioane];
		for (int i = 0; i < nrRaioane; i++) {
			this->produsePeRaion[i] = produsePeRaion[i];
		}
	}

	Magazin(const Magazin& copie) :id(++nrMagazine) {
		this->denumire = copie.denumire;
		this->incasari = copie.incasari;
		this->nrRaioane = copie.nrRaioane;
		this->produsePeRaion = nullptr;
		if (copie.produsePeRaion != nullptr) {
			this->produsePeRaion = new int[copie.nrRaioane];
			for (int i = 0; i < copie.nrRaioane; i++) {
				this->produsePeRaion[i] = copie.produsePeRaion[i];
			}
		}
	}

	int totalProduse() const {
		int total = 0;
		for (int i = 0; i < this->nrRaioane; i++) {
			total += this->produsePeRaion[i];
		}
		return total;
	}

	//adauga o incasare noua
	void operator+=(float suma) {
		if (suma > 0) {
			this->incasari += suma;
		}
	}

	//scade o cheltuiala
	void operator-=(float suma) {
		if (suma > 0 && suma <= this->incasari) {
			this->incasari -= suma;
		}
	}

	//comparam magazinele dupa incasari
	bool operator<(const Magazin& m) {
		return this->incasari < m.incasari;
	}

	//doua magazine sunt "egale" daca au acelasi numar total de produse
	bool operator==(const Magazin& m) {
		return this->totalProduse() == m.totalProduse();
	}

	//! intoarce true daca magazinul nu are incasari
	bool operator!() {
		return this->incasari == 0;
	}

	void afisare() {
		cout << endl << "-------------------------";
		cout << endl << "Id: " << this->id;
		cout << endl << "Denumire: " << this->denumire;
		cout << endl << "Incasari: " << this->incasari << " lei";
		cout << endl << "Raioane: " << this->nrRaioane << ", produse: " << this->totalProduse();
	}

	~Magazin() {
		if (this->produsePeRaion != nullptr) {
			delete[] this->produsePeRaion;
		}
	}
};

int Magazin::nrMagazine = 0;

int main() {
	Magazin m1;
	m1.afisare();

	if (!m1) {
		cout << endl << "Magazinul m1 nu are inca incasari!";
	}

	int produse[] = { 40, 25, 60 };
	Magazin m2("Mega Image", 15000, 3, produse);
	m2.afisare();

	m2 += 2500;
	m2 -= 1000;
	m2 -= 999999; //nu se scade, suma prea mare
	m2.afisare();

	Magazin m3 = m2;
	m3 += 100;

	if (m2 < m3) {
		cout << endl << "m3 are incasari mai mari decat m2";
	}
	else {
		cout << endl << "m2 are incasari mai mari sau egale cu m3";
	}

	if (m2 == m3) {
		cout << endl << "m2 si m3 au acelasi numar de produse";
	}

	if (!(m1 == m2)) {
		cout << endl << "m1 si m2 au numar diferit de produse";
	}

	cout << endl << "Numar magazine: " << Magazin::nrMagazine;

	return 0;
}
