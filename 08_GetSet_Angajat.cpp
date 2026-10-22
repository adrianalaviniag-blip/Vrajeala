#include<iostream>
#include<string>

using namespace std;

//Metode accesor (get si set) cu validari si exceptii

class Angajat {
private:
	const int id;
	string nume;
	float salariuBaza;
	int nrLuni;
	float* bonusuri;
public:
	static int nrAngajati;

	Angajat() :id(++nrAngajati) {
		this->nume = "Anonim";
		this->salariuBaza = 4050;
		this->nrLuni = 0;
		this->bonusuri = nullptr;
	}

	Angajat(string nume, float salariuBaza) :id(++nrAngajati) {
		this->nume = nume;
		this->salariuBaza = salariuBaza;
		this->nrLuni = 0;
		this->bonusuri = nullptr;
	}

	int getId() {
		return this->id;
	}

	string getNume() {
		return this->nume;
	}

	void setNume(string numeNou) {
		if (numeNou.length() >= 3) {
			this->nume = numeNou;
		}
		else {
			throw "Numele trebuie sa aiba minim 3 caractere!";
		}
	}

	float getSalariuBaza() {
		return this->salariuBaza;
	}

	void setSalariuBaza(float salariuNou) {
		if (salariuNou > 0) {
			this->salariuBaza = salariuNou;
		}
		else {
			throw 400;
		}
	}

	int getNrLuni() {
		return this->nrLuni;
	}

	//returnam o copie ca sa nu poata fi modificat vectorul din afara
	float* getBonusuri() {
		if (this->bonusuri == nullptr) {
			return nullptr;
		}
		float* copie = new float[this->nrLuni];
		for (int i = 0; i < this->nrLuni; i++) {
			copie[i] = this->bonusuri[i];
		}
		return copie;
	}

	void setBonusuri(float* bonusuriNoi, int nrLuniNou) {
		if (nrLuniNou <= 0 || bonusuriNoi == nullptr) {
			throw exception();
		}
		if (this->bonusuri != nullptr) {
			delete[] this->bonusuri;
		}
		this->nrLuni = nrLuniNou;
		this->bonusuri = new float[nrLuniNou];
		for (int i = 0; i < nrLuniNou; i++) {
			this->bonusuri[i] = bonusuriNoi[i];
		}
	}

	void afisare() {
		cout << endl << this->id << ". " << this->nume << " - salariu " << this->salariuBaza;
		cout << ", bonusuri pe " << this->nrLuni << " luni";
	}

	~Angajat() {
		if (this->bonusuri != nullptr) {
			delete[] this->bonusuri;
		}
	}
};

int Angajat::nrAngajati = 0;

int main() {
	Angajat a1("Ionescu Ana", 5200);
	a1.afisare();

	try {
		a1.setNume("Al");
	}
	catch (const char* mesaj) {
		cout << endl << "Eroare: " << mesaj;
	}

	try {
		a1.setSalariuBaza(-100);
	}
	catch (int cod) {
		cout << endl << "Eroare cu codul " << cod;
	}

	try {
		a1.setBonusuri(nullptr, 2);
	}
	catch (...) {
		cout << endl << "Bonusuri invalide!";
	}

	float bonusuri[] = { 300, 450, 200 };
	a1.setBonusuri(bonusuri, 3);
	a1.setSalariuBaza(5600);
	a1.afisare();

	float* copie = a1.getBonusuri();
	cout << endl << "Bonusuri: ";
	for (int i = 0; i < a1.getNrLuni(); i++) {
		cout << copie[i] << " ";
	}
	delete[] copie;

	return 0;
}
