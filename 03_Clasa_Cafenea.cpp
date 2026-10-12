#include<iostream>
#include<string>

using namespace std;

//Prima clasa - atribute, constructori, atribut constant si static

class Cafenea {
private:
	const int id;
	string nume;
	int nrBauturi;
	float* preturi;
public:
	static int nrCafenele;

	Cafenea() :id(++nrCafenele) {
		this->nume = "Cafenea fara nume";
		this->nrBauturi = 0;
		this->preturi = nullptr;
	}

	Cafenea(string nume) :id(++nrCafenele) {
		this->nume = nume;
		this->nrBauturi = 0;
		this->preturi = nullptr;
	}

	Cafenea(int id, string nume, int nrBauturi, float* preturi) :id(id) {
		nrCafenele++;
		this->nume = nume;
		this->nrBauturi = nrBauturi;
		this->preturi = new float[nrBauturi];
		for (int i = 0; i < nrBauturi; i++) {
			this->preturi[i] = preturi[i];
		}
	}

	float pretMediu() {
		if (this->nrBauturi == 0) {
			return 0;
		}
		float suma = 0;
		for (int i = 0; i < this->nrBauturi; i++) {
			suma += this->preturi[i];
		}
		return suma / this->nrBauturi;
	}

	float celMaiScumpPret() {
		if (this->nrBauturi == 0) {
			return 0;
		}
		float maxim = this->preturi[0];
		for (int i = 1; i < this->nrBauturi; i++) {
			if (this->preturi[i] > maxim) {
				maxim = this->preturi[i];
			}
		}
		return maxim;
	}

	int nrBauturiSubPret(float pretLimita) {
		int contor = 0;
		for (int i = 0; i < this->nrBauturi; i++) {
			if (this->preturi[i] < pretLimita) {
				contor++;
			}
		}
		return contor;
	}

	void afisare() {
		cout << endl << "-------------------------";
		cout << endl << "Id: " << this->id;
		cout << endl << "Nume: " << this->nume;
		cout << endl << "Nr. bauturi: " << this->nrBauturi;
		if (this->nrBauturi > 0) {
			cout << endl << "Preturi: ";
			for (int i = 0; i < this->nrBauturi - 1; i++) {
				cout << this->preturi[i] << " lei, ";
			}
			cout << this->preturi[this->nrBauturi - 1] << " lei.";
			cout << endl << "Pret mediu: " << this->pretMediu() << " lei";
		}
	}

	~Cafenea() {
		if (this->preturi != nullptr) {
			delete[] this->preturi;
		}
	}
};

int Cafenea::nrCafenele = 0;

int main() {
	Cafenea cafeneaGenerala;
	cafeneaGenerala.afisare();

	Cafenea cafeneaColt("Cafeneaua din colt");
	cafeneaColt.afisare();

	float preturi[] = { 9.5f, 14, 16.5f, 18 };
	Cafenea cafeneaCentru(10, "Coffee Centru", 4, preturi);
	cafeneaCentru.afisare();

	cout << endl << "Cel mai scump pret: " << cafeneaCentru.celMaiScumpPret();
	cout << endl << "Bauturi sub 15 lei: " << cafeneaCentru.nrBauturiSubPret(15);

	float preturi2[] = { 12, 15 };
	Cafenea* cafeneaParc = new Cafenea(11, "Coffee Parc", 2, preturi2);
	cafeneaParc->afisare();

	if (cafeneaParc->pretMediu() > cafeneaCentru.pretMediu()) {
		cout << endl << "Cafeneaua din parc e mai scumpa in medie!";
	}
	else {
		cout << endl << "Cafeneaua din centru e mai scumpa in medie!";
	}

	delete cafeneaParc;

	cout << endl << "Numar cafenele create: " << Cafenea::nrCafenele;

	return 0;
}
