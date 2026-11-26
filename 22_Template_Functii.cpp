#include<iostream>
#include<string>

using namespace std;

//Functii template (sabloane) - acelasi cod pentru mai multe tipuri de date

template<typename T>
T maxim(T a, T b) {
	return (a > b) ? a : b;
}

template<typename T>
void interschimbare(T& a, T& b) {
	T aux = a;
	a = b;
	b = aux;
}

template<typename T>
void afisareVector(T* vector, int dim) {
	cout << endl << "[ ";
	for (int i = 0; i < dim; i++) {
		cout << vector[i] << " ";
	}
	cout << "]";
}

template<typename T>
T sumaVector(T* vector, int dim) {
	T suma = T();
	for (int i = 0; i < dim; i++) {
		suma = suma + vector[i];
	}
	return suma;
}

template<typename T>
void sortare(T* vector, int dim) {
	for (int i = 0; i < dim - 1; i++) {
		for (int j = i + 1; j < dim; j++) {
			if (vector[j] < vector[i]) {
				interschimbare(vector[i], vector[j]);
			}
		}
	}
}

template<typename T>
int cautare(T* vector, int dim, T valoare) {
	for (int i = 0; i < dim; i++) {
		if (vector[i] == valoare) {
			return i;
		}
	}
	return -1;
}

//template cu doua tipuri diferite
template<typename T, typename U>
void afisarePereche(T prim, U doi) {
	cout << endl << "(" << prim << ", " << doi << ")";
}

//o clasa simpla pe care o putem folosi cu template-urile de mai sus
class Bautura {
private:
	string nume;
	float pret;
public:
	Bautura() :nume(""), pret(0) {}
	Bautura(string nume, float pret) :nume(nume), pret(pret) {}

	bool operator<(const Bautura& b) const {
		return this->pret < b.pret;
	}

	bool operator>(const Bautura& b) const {
		return this->pret > b.pret;
	}

	friend ostream& operator<<(ostream& out, const Bautura& b) {
		out << b.nume << "(" << b.pret << ")";
		return out;
	}
};

int main() {
	cout << endl << "maxim<int>(3, 7) = " << maxim<int>(3, 7);
	cout << endl << "maxim(2.5, 1.5) = " << maxim(2.5, 1.5);
	cout << endl << "maxim(string) = " << maxim(string("ana"), string("maria"));

	int x = 1, y = 2;
	interschimbare(x, y);
	cout << endl << "x = " << x << ", y = " << y;

	int numere[] = { 5, 3, 9, 1, 7 };
	sortare(numere, 5);
	afisareVector(numere, 5);
	cout << endl << "Suma: " << sumaVector(numere, 5);
	cout << endl << "Pozitia lui 9: " << cautare(numere, 5, 9);

	double reale[] = { 2.5, 1.25, 3.75 };
	sortare(reale, 3);
	afisareVector(reale, 3);
	cout << endl << "Suma: " << sumaVector(reale, 3);

	string cuvinte[] = { "pere", "mere", "banane" };
	sortare(cuvinte, 3);
	afisareVector(cuvinte, 3);
	cout << endl << "Concatenare: " << sumaVector(cuvinte, 3);

	Bautura bauturi[] = { Bautura("Latte", 16), Bautura("Espresso", 9), Bautura("Mocha", 18) };
	sortare(bauturi, 3);
	afisareVector(bauturi, 3);
	cout << endl << "Cea mai scumpa intre primele doua: " << maxim(bauturi[0], bauturi[1]);

	afisarePereche(1, "unu");
	afisarePereche(string("pi"), 3.14);
	afisarePereche('A', 65);

	return 0;
}
