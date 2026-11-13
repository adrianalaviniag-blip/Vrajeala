#include<iostream>
#include<string>

using namespace std;

//Functii virtuale, clase abstracte si polimorfism

class FormaGeometrica {
protected:
	string culoare;
public:
	FormaGeometrica(string culoare) :culoare(culoare) {}

	//functii virtuale pure -> clasa devine abstracta
	virtual float arie() = 0;
	virtual float perimetru() = 0;
	virtual string tip() = 0;

	//functie virtuala obisnuita
	virtual void afisare() {
		cout << endl << "Forma: " << this->tip() << ", culoare " << this->culoare;
		cout << endl << "  Arie: " << this->arie();
		cout << endl << "  Perimetru: " << this->perimetru();
	}

	//destructor virtual - foarte important cand stergem prin pointer la baza
	virtual ~FormaGeometrica() {}
};

class Cerc : public FormaGeometrica {
private:
	float raza;
public:
	Cerc(string culoare, float raza) :FormaGeometrica(culoare), raza(raza) {}

	float arie() override {
		return 3.14159f * raza * raza;
	}

	float perimetru() override {
		return 2 * 3.14159f * raza;
	}

	string tip() override {
		return "Cerc";
	}
};

class Dreptunghi : public FormaGeometrica {
protected:
	float lungime;
	float latime;
public:
	Dreptunghi(string culoare, float lungime, float latime)
		:FormaGeometrica(culoare), lungime(lungime), latime(latime) {}

	float arie() override {
		return lungime * latime;
	}

	float perimetru() override {
		return 2 * (lungime + latime);
	}

	string tip() override {
		return "Dreptunghi";
	}
};

class Patrat : public Dreptunghi {
public:
	Patrat(string culoare, float latura) :Dreptunghi(culoare, latura, latura) {}

	string tip() override {
		return "Patrat";
	}

	void afisare() override {
		FormaGeometrica::afisare();
		cout << endl << "  Latura: " << this->lungime;
	}
};

class Triunghi : public FormaGeometrica {
private:
	float a, b, c;
public:
	Triunghi(string culoare, float a, float b, float c) :FormaGeometrica(culoare), a(a), b(b), c(c) {}

	float perimetru() override {
		return a + b + c;
	}

	float arie() override {
		//formula lui Heron, fara sqrt din biblioteca
		float p = perimetru() / 2;
		float produs = p * (p - a) * (p - b) * (p - c);
		float x = produs;
		for (int i = 0; i < 20; i++) {
			x = (x + produs / x) / 2;
		}
		return x;
	}

	string tip() override {
		return "Triunghi";
	}
};

int main() {
	//FormaGeometrica f("rosu"); -> eroare, clasa abstracta

	const int NR_FORME = 4;
	FormaGeometrica* forme[NR_FORME];
	forme[0] = new Cerc("rosu", 2);
	forme[1] = new Dreptunghi("albastru", 4, 3);
	forme[2] = new Patrat("verde", 5);
	forme[3] = new Triunghi("galben", 3, 4, 5);

	float arieTotala = 0;
	for (int i = 0; i < NR_FORME; i++) {
		forme[i]->afisare(); //se apeleaza metoda din clasa reala a obiectului
		arieTotala += forme[i]->arie();
	}
	cout << endl << "Aria totala: " << arieTotala;

	int pozMax = 0;
	for (int i = 1; i < NR_FORME; i++) {
		if (forme[i]->arie() > forme[pozMax]->arie()) {
			pozMax = i;
		}
	}
	cout << endl << "Cea mai mare forma este: " << forme[pozMax]->tip();

	for (int i = 0; i < NR_FORME; i++) {
		delete forme[i];
	}

	return 0;
}
