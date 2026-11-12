#include<iostream>
#include<string>

using namespace std;

//Mostenire simpla: clasa de baza si clase derivate

class Animal {
protected:
	string nume;
	int varsta;
	float greutate;
public:
	Animal() :nume("Animal"), varsta(0), greutate(0) {
		cout << endl << "Constructor Animal (implicit)";
	}

	Animal(string nume, int varsta, float greutate) :nume(nume), varsta(varsta), greutate(greutate) {
		cout << endl << "Constructor Animal pentru " << nume;
	}

	string getNume() {
		return this->nume;
	}

	void hraneste(float kg) {
		if (kg > 0) {
			this->greutate += kg * 0.1f;
		}
	}

	void afisare() {
		cout << endl << "Nume: " << this->nume;
		cout << endl << "Varsta: " << this->varsta << " ani";
		cout << endl << "Greutate: " << this->greutate << " kg";
	}

	~Animal() {
		cout << endl << "Destructor Animal pentru " << this->nume;
	}
};

class Caine : public Animal {
private:
	string rasa;
	bool dresat;
public:
	Caine() :Animal(), rasa("Metis"), dresat(false) {
		cout << endl << "Constructor Caine (implicit)";
	}

	Caine(string nume, int varsta, float greutate, string rasa, bool dresat)
		:Animal(nume, varsta, greutate), rasa(rasa), dresat(dresat) {
		cout << endl << "Constructor Caine pentru " << nume;
	}

	void dreseaza() {
		this->dresat = true;
	}

	void latra() {
		cout << endl << this->nume << " face: Ham ham!";
	}

	//redefinim metoda afisare din clasa de baza
	void afisare() {
		cout << endl << "--- Caine ---";
		Animal::afisare();
		cout << endl << "Rasa: " << this->rasa;
		cout << endl << "Dresat: " << (this->dresat ? "da" : "nu");
	}

	~Caine() {
		cout << endl << "Destructor Caine pentru " << this->nume;
	}
};

class Pisica : public Animal {
private:
	int nrVieti;
public:
	Pisica(string nume, int varsta, float greutate) :Animal(nume, varsta, greutate), nrVieti(9) {}

	void miauna() {
		cout << endl << this->nume << " face: Miau!";
	}

	void pierdeOViata() {
		if (this->nrVieti > 0) {
			this->nrVieti--;
		}
	}

	void afisare() {
		cout << endl << "--- Pisica ---";
		Animal::afisare();
		cout << endl << "Vieti ramase: " << this->nrVieti;
	}
};

int main() {
	cout << endl << "Ordinea constructorilor: intai baza, apoi derivata";
	Caine rex("Rex", 4, 22.5f, "Ciobanesc german", false);
	rex.afisare();

	rex.dreseaza();
	rex.hraneste(2); //metoda mostenita din Animal
	rex.latra();
	rex.afisare();

	Pisica tom("Tom", 2, 4.2f);
	tom.miauna();
	tom.pierdeOViata();
	tom.afisare();

	//un obiect derivat poate fi folosit ca obiect de baza
	Animal a = rex; //se pastreaza doar partea de Animal (object slicing)
	a.afisare();

	Caine c;
	c.afisare();

	cout << endl << "Ordinea destructorilor: intai derivata, apoi baza";

	return 0;
}
