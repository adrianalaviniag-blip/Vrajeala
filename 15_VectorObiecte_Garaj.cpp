#include<iostream>
#include<string>

using namespace std;

//O clasa care contine un vector alocat dinamic de obiecte

class Autoturism {
private:
	string marca;
	int putere;
public:
	Autoturism() {
		this->marca = "Necunoscuta";
		this->putere = 0;
	}

	Autoturism(string marca, int putere) {
		this->marca = marca;
		this->putere = putere;
	}

	int getPutere() const {
		return this->putere;
	}

	string getMarca() const {
		return this->marca;
	}

	friend ostream& operator<<(ostream& out, const Autoturism& a) {
		out << a.marca << " (" << a.putere << " CP)";
		return out;
	}
};

class Garaj {
private:
	string adresa;
	int capacitate;
	int nrAutoturisme;
	Autoturism* autoturisme;
public:
	Garaj(string adresa, int capacitate) {
		this->adresa = adresa;
		this->capacitate = capacitate;
		this->nrAutoturisme = 0;
		this->autoturisme = new Autoturism[capacitate];
	}

	Garaj(const Garaj& copie) {
		this->adresa = copie.adresa;
		this->capacitate = copie.capacitate;
		this->nrAutoturisme = copie.nrAutoturisme;
		this->autoturisme = new Autoturism[copie.capacitate];
		for (int i = 0; i < copie.nrAutoturisme; i++) {
			this->autoturisme[i] = copie.autoturisme[i];
		}
	}

	Garaj& operator=(const Garaj& copie) {
		if (this != &copie) {
			delete[] this->autoturisme;
			this->adresa = copie.adresa;
			this->capacitate = copie.capacitate;
			this->nrAutoturisme = copie.nrAutoturisme;
			this->autoturisme = new Autoturism[copie.capacitate];
			for (int i = 0; i < copie.nrAutoturisme; i++) {
				this->autoturisme[i] = copie.autoturisme[i];
			}
		}
		return *this;
	}

	//operator += pentru a parca o masina
	Garaj& operator+=(const Autoturism& a) {
		if (this->nrAutoturisme < this->capacitate) {
			this->autoturisme[this->nrAutoturisme] = a;
			this->nrAutoturisme++;
		}
		else {
			cout << endl << "Garajul este plin! " << a.getMarca() << " nu mai incape.";
		}
		return *this;
	}

	Autoturism celMaiPuternic() {
		Autoturism maxim = this->autoturisme[0];
		for (int i = 1; i < this->nrAutoturisme; i++) {
			if (this->autoturisme[i].getPutere() > maxim.getPutere()) {
				maxim = this->autoturisme[i];
			}
		}
		return maxim;
	}

	int locuriLibere() {
		return this->capacitate - this->nrAutoturisme;
	}

	friend ostream& operator<<(ostream& out, const Garaj& g) {
		out << endl << "Garajul de la " << g.adresa << " ("
			<< g.nrAutoturisme << "/" << g.capacitate << "):";
		for (int i = 0; i < g.nrAutoturisme; i++) {
			out << endl << "  " << i + 1 << ". " << g.autoturisme[i];
		}
		return out;
	}

	~Garaj() {
		delete[] this->autoturisme;
	}
};

int main() {
	Garaj g("Str. Florilor 3", 3);
	g += Autoturism("Dacia Logan", 90);
	g += Autoturism("BMW X5", 340);
	cout << g;
	cout << endl << "Locuri libere: " << g.locuriLibere();

	g += Autoturism("Skoda Octavia", 150);
	g += Autoturism("Audi A4", 190); //nu mai incape
	cout << g;

	cout << endl << "Cel mai puternic: " << g.celMaiPuternic();

	Garaj g2 = g;
	Garaj g3("Str. Mica 1", 1);
	g3 = g2;
	cout << g3;

	return 0;
}
