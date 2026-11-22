#include<iostream>
#include<string>

using namespace std;

//Polimorfism: vector de pointeri la clasa de baza

class Angajat {
protected:
	const int id;
	string nume;
	float salariuBaza;
public:
	static int contor;

	Angajat(string nume, float salariuBaza) :id(++contor), nume(nume), salariuBaza(salariuBaza) {}

	virtual float calculSalariu() const = 0;
	virtual string functie() const = 0;

	virtual void afisare() const {
		cout << endl << this->id << ". " << this->nume << " (" << this->functie()
			<< ") - salariu: " << this->calculSalariu() << " lei";
	}

	bool operator<(const Angajat& a) const {
		return this->calculSalariu() < a.calculSalariu();
	}

	virtual ~Angajat() {}
};

int Angajat::contor = 0;

class Barista : public Angajat {
private:
	int nrTure;
	float bonusTura;
public:
	Barista(string nume, float salariuBaza, int nrTure, float bonusTura)
		:Angajat(nume, salariuBaza), nrTure(nrTure), bonusTura(bonusTura) {}

	float calculSalariu() const override {
		return this->salariuBaza + this->nrTure * this->bonusTura;
	}

	string functie() const override {
		return "Barista";
	}
};

class Manager : public Angajat {
private:
	int nrSubordonati;
public:
	Manager(string nume, float salariuBaza, int nrSubordonati)
		:Angajat(nume, salariuBaza), nrSubordonati(nrSubordonati) {}

	float calculSalariu() const override {
		return this->salariuBaza * 1.2f + this->nrSubordonati * 100;
	}

	string functie() const override {
		return "Manager";
	}

	void afisare() const override {
		Angajat::afisare();
		cout << " | subordonati: " << this->nrSubordonati;
	}
};

class Programator : public Angajat {
private:
	string limbaj;
	int nrProiecte;
public:
	Programator(string nume, float salariuBaza, string limbaj, int nrProiecte)
		:Angajat(nume, salariuBaza), limbaj(limbaj), nrProiecte(nrProiecte) {}

	float calculSalariu() const override {
		return this->salariuBaza + this->nrProiecte * 500;
	}

	string functie() const override {
		return "Programator " + this->limbaj;
	}
};

float totalSalarii(Angajat** angajati, int nr) {
	float total = 0;
	for (int i = 0; i < nr; i++) {
		total += angajati[i]->calculSalariu();
	}
	return total;
}

void sortareDupaSalariu(Angajat** angajati, int nr) {
	for (int i = 0; i < nr - 1; i++) {
		for (int j = i + 1; j < nr; j++) {
			if (*angajati[j] < *angajati[i]) {
				Angajat* aux = angajati[i];
				angajati[i] = angajati[j];
				angajati[j] = aux;
			}
		}
	}
}

int main() {
	const int NR = 5;
	Angajat* angajati[NR];
	angajati[0] = new Barista("Ana", 4050, 20, 30);
	angajati[1] = new Manager("Mihai", 6000, 8);
	angajati[2] = new Programator("Lavinia", 7000, "C++", 2);
	angajati[3] = new Barista("Radu", 4050, 15, 30);
	angajati[4] = new Programator("Ioana", 8000, "Java", 3);

	cout << endl << "Lista angajatilor:";
	for (int i = 0; i < NR; i++) {
		angajati[i]->afisare();
	}

	cout << endl << endl << "Total salarii: " << totalSalarii(angajati, NR) << " lei";

	sortareDupaSalariu(angajati, NR);
	cout << endl << endl << "Sortati crescator dupa salariu:";
	for (int i = 0; i < NR; i++) {
		angajati[i]->afisare();
	}

	for (int i = 0; i < NR; i++) {
		delete angajati[i];
	}

	return 0;
}
