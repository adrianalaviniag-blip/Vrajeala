#include<iostream>
#include<string>

using namespace std;

//Operatorul de atribuire (operator=)

class Telefon {
private:
	const int id;
	string model;
	float pret;
	int nrAplicatii;
	string* aplicatii;
public:
	static int nrTelefoane;

	Telefon() :id(++nrTelefoane) {
		this->model = "Telefon generic";
		this->pret = 500;
		this->nrAplicatii = 0;
		this->aplicatii = nullptr;
	}

	Telefon(string model, float pret, int nrAplicatii, string* aplicatii) :id(++nrTelefoane) {
		this->model = model;
		this->pret = pret;
		this->nrAplicatii = nrAplicatii;
		this->aplicatii = new string[nrAplicatii];
		for (int i = 0; i < nrAplicatii; i++) {
			this->aplicatii[i] = aplicatii[i];
		}
	}

	Telefon(const Telefon& copie) :id(++nrTelefoane) {
		this->model = copie.model;
		this->pret = copie.pret;
		this->nrAplicatii = copie.nrAplicatii;
		if (copie.aplicatii != nullptr) {
			this->aplicatii = new string[copie.nrAplicatii];
			for (int i = 0; i < copie.nrAplicatii; i++) {
				this->aplicatii[i] = copie.aplicatii[i];
			}
		}
		else {
			this->aplicatii = nullptr;
		}
	}

	//operatorul = : obiectul exista deja, deci intai stergem ce avea
	Telefon& operator=(const Telefon& copie) {
		cout << endl << "S-a apelat operatorul =";
		if (this == &copie) {
			return *this; //evitam auto-atribuirea t1 = t1
		}

		if (this->aplicatii != nullptr) {
			delete[] this->aplicatii;
			this->aplicatii = nullptr;
		}

		this->model = copie.model;
		this->pret = copie.pret;
		this->nrAplicatii = copie.nrAplicatii;
		if (copie.aplicatii != nullptr) {
			this->aplicatii = new string[copie.nrAplicatii];
			for (int i = 0; i < copie.nrAplicatii; i++) {
				this->aplicatii[i] = copie.aplicatii[i];
			}
		}
		return *this;
	}

	void instaleazaAplicatie(string aplicatie) {
		string* copie = new string[this->nrAplicatii + 1];
		for (int i = 0; i < this->nrAplicatii; i++) {
			copie[i] = this->aplicatii[i];
		}
		copie[this->nrAplicatii] = aplicatie;
		if (this->aplicatii != nullptr) {
			delete[] this->aplicatii;
		}
		this->aplicatii = copie;
		this->nrAplicatii++;
	}

	void afisare() {
		cout << endl << "-------------------------";
		cout << endl << "Id: " << this->id;
		cout << endl << "Model: " << this->model;
		cout << endl << "Pret: " << this->pret << " lei";
		cout << endl << "Aplicatii (" << this->nrAplicatii << "): ";
		for (int i = 0; i < this->nrAplicatii; i++) {
			cout << this->aplicatii[i] << " ";
		}
	}

	~Telefon() {
		if (this->aplicatii != nullptr) {
			delete[] this->aplicatii;
		}
	}
};

int Telefon::nrTelefoane = 0;

int main() {
	string aplicatii[] = { "WhatsApp", "Spotify", "Waze" };
	Telefon t1("Samsung A55", 1800, 3, aplicatii);
	t1.afisare();

	Telefon t2;
	t2.afisare();

	t2 = t1; //operator=
	t2.afisare();

	t2.instaleazaAplicatie("Instagram");
	cout << endl << "Dupa instalare pe t2, t1 ramane neschimbat:";
	t1.afisare();
	t2.afisare();

	Telefon t3, t4;
	t4 = t3 = t2; //atribuire in lant, posibila pentru ca returnam Telefon&
	t4.afisare();

	t1 = t1; //auto-atribuire
	t1.afisare();

	cout << endl << "Numar telefoane: " << Telefon::nrTelefoane;

	return 0;
}
