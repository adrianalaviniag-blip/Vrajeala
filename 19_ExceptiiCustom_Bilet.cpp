#include<iostream>
#include<string>
#include<exception>

using namespace std;

//Exceptii proprii derivate din std::exception

class ExceptieBilet : public exception {
private:
	string mesaj;
public:
	ExceptieBilet(string mesaj) :mesaj(mesaj) {}

	const char* what() const noexcept override {
		return this->mesaj.c_str();
	}
};

class ExceptieLocOcupat : public ExceptieBilet {
private:
	int loc;
public:
	ExceptieLocOcupat(int loc) :ExceptieBilet("Locul este deja ocupat!"), loc(loc) {}

	int getLoc() const {
		return this->loc;
	}
};

class Spectacol {
private:
	string titlu;
	float pretBilet;
	int nrLocuri;
	bool* ocupat;
	float incasari;
public:
	Spectacol(string titlu, float pretBilet, int nrLocuri) {
		if (pretBilet <= 0) {
			throw ExceptieBilet("Pretul biletului trebuie sa fie pozitiv!");
		}
		if (nrLocuri <= 0) {
			throw ExceptieBilet("Sala trebuie sa aiba cel putin un loc!");
		}
		this->titlu = titlu;
		this->pretBilet = pretBilet;
		this->nrLocuri = nrLocuri;
		this->incasari = 0;
		this->ocupat = new bool[nrLocuri];
		for (int i = 0; i < nrLocuri; i++) {
			this->ocupat[i] = false;
		}
	}

	Spectacol(const Spectacol&) = delete; //interzicem copierea
	Spectacol& operator=(const Spectacol&) = delete;

	void cumparaBilet(int loc, float sumaPlatita) {
		if (loc < 1 || loc > this->nrLocuri) {
			throw out_of_range("Loc inexistent in sala!");
		}
		if (this->ocupat[loc - 1]) {
			throw ExceptieLocOcupat(loc);
		}
		if (sumaPlatita < this->pretBilet) {
			throw ExceptieBilet("Suma platita este prea mica!");
		}
		this->ocupat[loc - 1] = true;
		this->incasari += this->pretBilet;
		cout << endl << "Bilet cumparat la locul " << loc << ". Rest: "
			<< sumaPlatita - this->pretBilet << " lei";
	}

	int locuriLibere() {
		int contor = 0;
		for (int i = 0; i < this->nrLocuri; i++) {
			if (!this->ocupat[i]) {
				contor++;
			}
		}
		return contor;
	}

	void afisare() {
		cout << endl << "Spectacol: " << this->titlu << " | incasari: " << this->incasari
			<< " lei | locuri libere: " << this->locuriLibere() << "/" << this->nrLocuri;
	}

	~Spectacol() {
		delete[] this->ocupat;
	}
};

void incercaCumparare(Spectacol& s, int loc, float suma) {
	try {
		s.cumparaBilet(loc, suma);
	}
	//ordinea conteaza: intai clasa derivata, apoi cea de baza
	catch (ExceptieLocOcupat& e) {
		cout << endl << "Eroare: " << e.what() << " (locul " << e.getLoc() << ")";
	}
	catch (ExceptieBilet& e) {
		cout << endl << "Eroare bilet: " << e.what();
	}
	catch (exception& e) {
		cout << endl << "Eroare generala: " << e.what();
	}
}

int main() {
	try {
		Spectacol gresit("Test", -10, 50);
	}
	catch (ExceptieBilet& e) {
		cout << endl << "Nu s-a creat spectacolul: " << e.what();
	}

	Spectacol s("Lacul Lebedelor", 80, 5);
	s.afisare();

	incercaCumparare(s, 1, 100);
	incercaCumparare(s, 2, 80);
	incercaCumparare(s, 1, 80);  //loc ocupat
	incercaCumparare(s, 3, 50);  //bani prea putini
	incercaCumparare(s, 9, 80);  //loc inexistent

	s.afisare();

	return 0;
}
