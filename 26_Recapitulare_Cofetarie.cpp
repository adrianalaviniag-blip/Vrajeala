#include<iostream>
#include<string>
#include<fstream>
#include<vector>

using namespace std;

//Recapitulare finala: clase, mostenire, virtual, operatori, exceptii, fisiere, STL

class ExceptieCofetarie : public exception {
private:
	string mesaj;
public:
	ExceptieCofetarie(string mesaj) :mesaj(mesaj) {}
	const char* what() const noexcept override {
		return mesaj.c_str();
	}
};

class Desert {
protected:
	string nume;
	float pret;
	int gramaj;
public:
	Desert(string nume, float pret, int gramaj) :nume(nume), pret(pret), gramaj(gramaj) {
		if (pret <= 0) {
			throw ExceptieCofetarie("Pret invalid pentru " + nume);
		}
	}

	virtual float pretFinal() const {
		return this->pret;
	}

	virtual string categorie() const = 0;

	friend ostream& operator<<(ostream& out, const Desert& d) {
		out << d.categorie() << " " << d.nume << ", " << d.gramaj << "g - "
			<< d.pretFinal() << " lei";
		return out;
	}

	void scriereFisier(ofstream& fout) const {
		fout << this->categorie() << " " << this->nume << " " << this->pretFinal() << endl;
	}

	virtual ~Desert() {}
};

class Prajitura : public Desert {
private:
	bool areFrisca;
public:
	Prajitura(string nume, float pret, int gramaj, bool areFrisca)
		:Desert(nume, pret, gramaj), areFrisca(areFrisca) {}

	float pretFinal() const override {
		return this->areFrisca ? this->pret + 2 : this->pret;
	}

	string categorie() const override {
		return "Prajitura";
	}
};

class Tort : public Desert {
private:
	int nrEtaje;
public:
	Tort(string nume, float pret, int gramaj, int nrEtaje)
		:Desert(nume, pret, gramaj), nrEtaje(nrEtaje) {}

	float pretFinal() const override {
		return this->pret * this->nrEtaje;
	}

	string categorie() const override {
		return "Tort";
	}
};

class Cofetarie {
private:
	string denumire;
	vector<Desert*> deserturi;
public:
	Cofetarie(string denumire) :denumire(denumire) {}

	Cofetarie(const Cofetarie&) = delete;

	Cofetarie& operator+=(Desert* d) {
		this->deserturi.push_back(d);
		return *this;
	}

	float valoareTotala() const {
		float total = 0;
		for (Desert* d : this->deserturi) {
			total += d->pretFinal();
		}
		return total;
	}

	void salvare(string numeFisier) const {
		ofstream fout(numeFisier);
		for (Desert* d : this->deserturi) {
			d->scriereFisier(fout);
		}
		fout.close();
	}

	friend ostream& operator<<(ostream& out, const Cofetarie& c) {
		out << endl << "Cofetaria " << c.denumire << ":";
		for (Desert* d : c.deserturi) {
			out << endl << "  " << *d;
		}
		return out;
	}

	~Cofetarie() {
		for (Desert* d : this->deserturi) {
			delete d;
		}
	}
};

int main() {
	Cofetarie cofetarie("Dulce Bucuresti");
	cofetarie += new Prajitura("Ecler", 9, 90, true);
	cofetarie += new Prajitura("Amandina", 8, 100, false);
	cofetarie += new Tort("Diplomat", 120, 1500, 2);
	try {
		cofetarie += new Prajitura("Savarina", -5, 120, true);
	}
	catch (ExceptieCofetarie& e) {
		cout << endl << "Eroare: " << e.what();
	}

	cout << cofetarie;
	cout << endl << "Valoare totala: " << cofetarie.valoareTotala() << " lei";

	cofetarie.salvare("deserturi.txt");
	cout << endl << "Deserturile au fost salvate in deserturi.txt";

	return 0;
}
