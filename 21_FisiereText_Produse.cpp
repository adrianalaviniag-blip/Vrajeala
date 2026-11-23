#include<iostream>
#include<string>
#include<fstream>

using namespace std;

//Lucrul cu fisiere text: ofstream si ifstream

class Produs {
private:
	int cod;
	string denumire;
	float pret;
	int cantitate;
public:
	Produs() :cod(0), denumire("Necunoscut"), pret(0), cantitate(0) {}

	Produs(int cod, string denumire, float pret, int cantitate)
		:cod(cod), denumire(denumire), pret(pret), cantitate(cantitate) {}

	float valoareStoc() const {
		return this->pret * this->cantitate;
	}

	int getCantitate() const {
		return this->cantitate;
	}

	string getDenumire() const {
		return this->denumire;
	}

	friend ostream& operator<<(ostream& out, const Produs& p) {
		out << p.cod << ". " << p.denumire << " - " << p.pret << " lei x "
			<< p.cantitate << " buc";
		return out;
	}

	//scriere in fisier text: valorile separate prin spatiu, cate un produs pe linie
	friend ofstream& operator<<(ofstream& fout, const Produs& p) {
		fout << p.cod << " " << p.denumire << " " << p.pret << " " << p.cantitate << endl;
		return fout;
	}

	//citire din fisier text
	friend ifstream& operator>>(ifstream& fin, Produs& p) {
		fin >> p.cod >> p.denumire >> p.pret >> p.cantitate;
		return fin;
	}
};

void scriereProduse(string numeFisier, Produs* produse, int nr) {
	ofstream fout(numeFisier);
	if (!fout.is_open()) {
		cout << endl << "Nu s-a putut deschide fisierul pentru scriere!";
		return;
	}
	fout << nr << endl; //pe prima linie scriem cate produse sunt
	for (int i = 0; i < nr; i++) {
		fout << produse[i];
	}
	fout.close();
	cout << endl << "Am scris " << nr << " produse in " << numeFisier;
}

Produs* citireProduse(string numeFisier, int& nr) {
	ifstream fin(numeFisier);
	if (!fin.is_open()) {
		cout << endl << "Nu s-a putut deschide fisierul pentru citire!";
		nr = 0;
		return nullptr;
	}
	fin >> nr;
	Produs* produse = new Produs[nr];
	for (int i = 0; i < nr; i++) {
		fin >> produse[i];
	}
	fin.close();
	return produse;
}

void raportStocMic(string numeFisier, Produs* produse, int nr, int prag) {
	ofstream fout(numeFisier);
	fout << "RAPORT - produse cu stoc sub " << prag << " bucati" << endl;
	for (int i = 0; i < nr; i++) {
		if (produse[i].getCantitate() < prag) {
			fout << "- " << produse[i].getDenumire() << endl;
		}
	}
	fout.close();
}

void afisareFisier(string numeFisier) {
	ifstream fin(numeFisier);
	string linie;
	cout << endl << "Continutul fisierului " << numeFisier << ":";
	while (getline(fin, linie)) {
		cout << endl << "  " << linie;
	}
	fin.close();
}

int main() {
	Produs produse[4] = {
		Produs(1, "Cafea", 45.5f, 20),
		Produs(2, "Lapte", 7.2f, 3),
		Produs(3, "Zahar", 5, 50),
		Produs(4, "Ciocolata", 12, 2)
	};

	scriereProduse("produse.txt", produse, 4);
	afisareFisier("produse.txt");

	int nrCitite = 0;
	Produs* citite = citireProduse("produse.txt", nrCitite);

	float valoareTotala = 0;
	cout << endl << "Produse citite din fisier:";
	for (int i = 0; i < nrCitite; i++) {
		cout << endl << citite[i];
		valoareTotala += citite[i].valoareStoc();
	}
	cout << endl << "Valoarea totala a stocului: " << valoareTotala << " lei";

	raportStocMic("raport.txt", citite, nrCitite, 5);
	afisareFisier("raport.txt");

	delete[] citite;

	return 0;
}
