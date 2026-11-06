#include<iostream>
#include<string>

using namespace std;

//Compunere (relatia "has-a"): o clasa are ca atribut un obiect din alta clasa

class Adresa {
private:
	string oras;
	string strada;
	int numar;
public:
	Adresa() {
		this->oras = "Bucuresti";
		this->strada = "Necunoscuta";
		this->numar = 0;
	}

	Adresa(string oras, string strada, int numar) {
		this->oras = oras;
		this->strada = strada;
		this->numar = numar;
	}

	string getOras() const {
		return this->oras;
	}

	void setNumar(int numar) {
		if (numar > 0) {
			this->numar = numar;
		}
	}

	friend ostream& operator<<(ostream& out, const Adresa& a) {
		out << "Str. " << a.strada << " nr. " << a.numar << ", " << a.oras;
		return out;
	}
};

class Facultate {
private:
	const int id;
	string denumire;
	Adresa adresa; //obiect membru
	int nrSpecializari;
	string* specializari;
public:
	static int nrFacultati;

	Facultate() :id(++nrFacultati), adresa() {
		this->denumire = "Facultate";
		this->nrSpecializari = 0;
		this->specializari = nullptr;
	}

	Facultate(string denumire, Adresa adresa, int nrSpecializari, string* specializari)
		:id(++nrFacultati), adresa(adresa) {
		this->denumire = denumire;
		this->nrSpecializari = nrSpecializari;
		this->specializari = new string[nrSpecializari];
		for (int i = 0; i < nrSpecializari; i++) {
			this->specializari[i] = specializari[i];
		}
	}

	Facultate(const Facultate& copie) :id(++nrFacultati), adresa(copie.adresa) {
		this->denumire = copie.denumire;
		this->nrSpecializari = copie.nrSpecializari;
		this->specializari = nullptr;
		if (copie.specializari != nullptr) {
			this->specializari = new string[copie.nrSpecializari];
			for (int i = 0; i < copie.nrSpecializari; i++) {
				this->specializari[i] = copie.specializari[i];
			}
		}
	}

	Adresa getAdresa() const {
		return this->adresa;
	}

	void mutaLaNumarul(int numarNou) {
		this->adresa.setNumar(numarNou);
	}

	bool areSpecializarea(string specializare) {
		for (int i = 0; i < this->nrSpecializari; i++) {
			if (this->specializari[i] == specializare) {
				return true;
			}
		}
		return false;
	}

	friend ostream& operator<<(ostream& out, const Facultate& f) {
		out << endl << "-------------------------";
		out << endl << "Id: " << f.id;
		out << endl << "Denumire: " << f.denumire;
		out << endl << "Adresa: " << f.adresa;
		out << endl << "Specializari: ";
		for (int i = 0; i < f.nrSpecializari; i++) {
			out << f.specializari[i] << "; ";
		}
		return out;
	}

	~Facultate() {
		if (this->specializari != nullptr) {
			delete[] this->specializari;
		}
	}
};

int Facultate::nrFacultati = 0;

int main() {
	Adresa adresaASE("Bucuresti", "Piata Romana", 6);
	cout << endl << "Adresa: " << adresaASE;

	string specializari[] = { "Informatica Economica", "Cibernetica", "Statistica" };
	Facultate csie("CSIE", adresaASE, 3, specializari);
	cout << csie;

	if (csie.areSpecializarea("Informatica Economica")) {
		cout << endl << "CSIE are specializarea Informatica Economica!";
	}

	Facultate copie = csie;
	copie.mutaLaNumarul(15);
	cout << copie;
	cout << endl << "Originalul are tot adresa: " << csie.getAdresa();

	Facultate f;
	cout << f;
	cout << endl << "Oras implicit: " << f.getAdresa().getOras();

	return 0;
}
