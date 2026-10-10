#include<iostream>

using namespace std;

//Recapitulare - vectori statici si functii

struct Carte {
	int nrPagini;
	float pret;
	char titlu[50];
};

void afisareCarte(Carte c) {
	cout << endl << "Cartea " << c.titlu << " are " << c.nrPagini
		<< " pagini si costa " << c.pret << " lei.";
}

int sumaVector(int vector[], int dim) {
	int suma = 0;
	for (int i = 0; i < dim; i++) {
		suma += vector[i];
	}
	return suma;
}

float medieVector(int vector[], int dim) {
	if (dim <= 0) {
		return 0;
	}
	return (float)sumaVector(vector, dim) / dim;
}

int minimVector(int vector[], int dim) {
	int minim = vector[0];
	for (int i = 1; i < dim; i++) {
		if (vector[i] < minim) {
			minim = vector[i];
		}
	}
	return minim;
}

int pozitieMinim(int vector[], int dim) {
	int pozitie = 0;
	for (int i = 1; i < dim; i++) {
		if (vector[i] < vector[pozitie]) {
			pozitie = i;
		}
	}
	return pozitie;
}

int numarElementePare(int vector[], int dim) {
	int contor = 0;
	for (int i = 0; i < dim; i++) {
		if (vector[i] % 2 == 0) {
			contor++;
		}
	}
	return contor;
}

void afisareVector(int vector[], int dim) {
	cout << endl << "Elementele vectorului: ";
	for (int i = 0; i < dim; i++) {
		cout << vector[i] << " ";
	}
}

void inversareVector(int vector[], int dim) {
	for (int i = 0; i < dim / 2; i++) {
		int aux = vector[i];
		vector[i] = vector[dim - 1 - i];
		vector[dim - 1 - i] = aux;
	}
}

void sortareCrescatoare(int vector[], int dim) {
	for (int i = 0; i < dim - 1; i++) {
		for (int j = i + 1; j < dim; j++) {
			if (vector[i] > vector[j]) {
				int aux = vector[i];
				vector[i] = vector[j];
				vector[j] = aux;
			}
		}
	}
}

bool cautareElement(int vector[], int dim, int valoare) {
	for (int i = 0; i < dim; i++) {
		if (vector[i] == valoare) {
			return true;
		}
	}
	return false;
}

int main() {
	cout << "Recapitulare vectori!";

	Carte c = { 320, 45.5f, "Ion" };
	afisareCarte(c);

	int note[] = { 7, 10, 4, 9, 8, 6 };
	int dim = 6;

	afisareVector(note, dim);
	cout << endl << "Suma: " << sumaVector(note, dim);
	cout << endl << "Media: " << medieVector(note, dim);
	cout << endl << "Minimul: " << minimVector(note, dim);
	cout << endl << "Pozitia minimului: " << pozitieMinim(note, dim);
	cout << endl << "Numere pare: " << numarElementePare(note, dim);

	inversareVector(note, dim);
	cout << endl << "Dupa inversare:";
	afisareVector(note, dim);

	sortareCrescatoare(note, dim);
	cout << endl << "Dupa sortare:";
	afisareVector(note, dim);

	if (cautareElement(note, dim, 9)) {
		cout << endl << "Nota 9 exista in vector!";
	}
	else {
		cout << endl << "Nota 9 nu exista in vector!";
	}

	return 0;
}
