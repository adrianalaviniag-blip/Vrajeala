#include<iostream>
#include<string>

using namespace std;

//Constructorul de copiere

class Masina {
private:
	const int id;
	string marca;
	int anFabricatie;
	int nrRevizii;
	int* kilometriRevizii;
public:
	static int nrMasini;

	Masina() :id(++nrMasini) {
		this->marca = "Dacia";
		this->anFabricatie = 2020;
		this->nrRevizii = 0;
		this->kilometriRevizii = nullptr;
	}

	Masina(string marca, int anFabricatie, int nrRevizii, int* kilometriRevizii) :id(++nrMasini) {
		this->marca = marca;
		this->anFabricatie = anFabricatie;
		this->nrRevizii = nrRevizii;
		this->kilometriRevizii = new int[nrRevizii];
		for (int i = 0; i < nrRevizii; i++) {
			this->kilometriRevizii[i] = kilometriRevizii[i];
		}
	}

	//constructorul de copiere - copiem in profunzime (deep copy)
	Masina(const Masina& copie) :id(++nrMasini) {
		cout << endl << "S-a apelat constructorul de copiere!";
		this->marca = copie.marca;
		this->anFabricatie = copie.anFabricatie;
		this->nrRevizii = copie.nrRevizii;
		if (copie.kilometriRevizii != nullptr) {
			this->kilometriRevizii = new int[copie.nrRevizii];
			for (int i = 0; i < copie.nrRevizii; i++) {
				this->kilometriRevizii[i] = copie.kilometriRevizii[i];
			}
		}
		else {
			this->kilometriRevizii = nullptr;
		}
	}

	void modificaRevizie(int index, int km) {
		if (index >= 0 && index < this->nrRevizii) {
			this->kilometriRevizii[index] = km;
		}
	}

	int vechime(int anCurent) {
		return anCurent - this->anFabricatie;
	}

	void afisare() {
		cout << endl << "-------------------------";
		cout << endl << "Id: " << this->id;
		cout << endl << "Marca: " << this->marca;
		cout << endl << "An fabricatie: " << this->anFabricatie;
		cout << endl << "Nr. revizii: " << this->nrRevizii;
		if (this->nrRevizii > 0) {
			cout << endl << "Revizii la km: ";
			for (int i = 0; i < this->nrRevizii; i++) {
				cout << this->kilometriRevizii[i] << " ";
			}
		}
	}

	~Masina() {
		if (this->kilometriRevizii != nullptr) {
			delete[] this->kilometriRevizii;
		}
	}
};

int Masina::nrMasini = 0;

//transmitere prin valoare -> se apeleaza constructorul de copiere
void afisarePrinValoare(Masina m) {
	cout << endl << "Afisare prin valoare:";
	m.afisare();
}

//transmitere prin referinta -> NU se apeleaza constructorul de copiere
void afisarePrinReferinta(Masina& m) {
	cout << endl << "Afisare prin referinta:";
	m.afisare();
}

//returnare prin valoare
Masina creareMasinaNoua() {
	int km[] = { 15000 };
	Masina m("Toyota", 2024, 1, km);
	return m;
}

int main() {
	int km[] = { 10000, 20000, 30000 };
	Masina m1("Volkswagen", 2018, 3, km);
	m1.afisare();

	Masina m2 = m1; //constructor de copiere
	m2.afisare();

	Masina m3(m1); //tot constructor de copiere
	m3.modificaRevizie(0, 12345);

	cout << endl << "Modificarea copiei nu afecteaza originalul:";
	m1.afisare();
	m3.afisare();

	afisarePrinValoare(m1);
	afisarePrinReferinta(m1);

	Masina m4 = creareMasinaNoua();
	m4.afisare();

	cout << endl << "Vechime m1: " << m1.vechime(2026) << " ani";
	cout << endl << "Numar masini: " << Masina::nrMasini;

	return 0;
}
