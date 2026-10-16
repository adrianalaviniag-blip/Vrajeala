#include<iostream>
#include<string>
#include<cstring>

using namespace std;

//Clasa cu char* alocat dinamic si destructor

class Farmacie {
private:
	const int id;
	char* nume;
	bool deschisNonStop;
	int nrMedicamente;
	float* stocuri;
public:
	static int nrFarmacii;

	Farmacie() :id(++nrFarmacii) {
		this->nume = new char[strlen("Farmacie") + 1];
		strcpy(this->nume, "Farmacie");
		this->deschisNonStop = false;
		this->nrMedicamente = 0;
		this->stocuri = nullptr;
	}

	Farmacie(const char* nume, bool deschisNonStop, int nrMedicamente, float* stocuri) :id(++nrFarmacii) {
		this->nume = new char[strlen(nume) + 1];
		strcpy(this->nume, nume);
		this->deschisNonStop = deschisNonStop;
		this->nrMedicamente = nrMedicamente;
		this->stocuri = new float[nrMedicamente];
		for (int i = 0; i < nrMedicamente; i++) {
			this->stocuri[i] = stocuri[i];
		}
	}

	float stocTotal() {
		float total = 0;
		for (int i = 0; i < this->nrMedicamente; i++) {
			total += this->stocuri[i];
		}
		return total;
	}

	int nrMedicamenteEpuizate() {
		int contor = 0;
		for (int i = 0; i < this->nrMedicamente; i++) {
			if (this->stocuri[i] == 0) {
				contor++;
			}
		}
		return contor;
	}

	void reaprovizionare(int index, float cantitate) {
		if (index >= 0 && index < this->nrMedicamente && cantitate > 0) {
			this->stocuri[index] += cantitate;
		}
	}

	void schimbaNume(const char* numeNou) {
		if (this->nume != nullptr) {
			delete[] this->nume;
		}
		this->nume = new char[strlen(numeNou) + 1];
		strcpy(this->nume, numeNou);
	}

	void afisare() {
		cout << endl << "-------------------------";
		cout << endl << "Id: " << this->id;
		cout << endl << "Nume: " << this->nume;
		cout << endl << "Program: " << (this->deschisNonStop ? "NON-STOP" : "normal");
		cout << endl << "Nr. medicamente: " << this->nrMedicamente;
		if (this->nrMedicamente > 0) {
			cout << endl << "Stocuri: ";
			for (int i = 0; i < this->nrMedicamente; i++) {
				cout << this->stocuri[i] << " ";
			}
		}
	}

	~Farmacie() {
		if (this->nume != nullptr) {
			delete[] this->nume;
		}
		if (this->stocuri != nullptr) {
			delete[] this->stocuri;
		}
	}
};

int Farmacie::nrFarmacii = 0;

int main() {
	Farmacie f1;
	f1.afisare();

	float stocuri[] = { 10, 0, 25, 0, 4 };
	Farmacie f2("Farmacia Inimii", true, 5, stocuri);
	f2.afisare();

	cout << endl << "Stoc total: " << f2.stocTotal();
	cout << endl << "Medicamente epuizate: " << f2.nrMedicamenteEpuizate();

	f2.reaprovizionare(1, 30);
	f2.reaprovizionare(3, 15);
	f2.reaprovizionare(10, 5); //index invalid, nu se intampla nimic
	cout << endl << "Dupa reaprovizionare:";
	f2.afisare();
	cout << endl << "Medicamente epuizate: " << f2.nrMedicamenteEpuizate();

	f1.schimbaNume("Farmacia de Garda");
	f1.afisare();

	float stocuri3[] = { 7, 9 };
	Farmacie* f3 = new Farmacie("Farmacia Centrala", false, 2, stocuri3);
	f3->afisare();
	delete f3;

	cout << endl << "Numar farmacii: " << Farmacie::nrFarmacii;

	return 0;
}
