#include<iostream>
#include<cstring>

using namespace std;

//Recapitulare - pointeri, alocare dinamica, char*

struct Student {
	int varsta;
	char* nume;
	float medie;
};

Student creareStudent(int varsta, const char* nume, float medie) {
	Student s;
	s.varsta = varsta;
	s.nume = new char[strlen(nume) + 1];
	strcpy(s.nume, nume);
	s.medie = medie;
	return s;
}

void afisareStudent(Student s) {
	cout << endl << "Studentul " << s.nume << " are " << s.varsta
		<< " ani si media " << s.medie;
}

void dezalocareStudent(Student& s) {
	if (s.nume != nullptr) {
		delete[] s.nume;
		s.nume = nullptr;
	}
}

void interschimbare(int* a, int* b) {
	int aux = *a;
	*a = *b;
	*b = aux;
}

void adaugareElement(int** vector, int* dim, int valoare) {
	int* copie = new int[*dim + 1];
	for (int i = 0; i < *dim; i++) {
		copie[i] = (*vector)[i];
	}
	copie[*dim] = valoare;

	delete[] * vector;
	*vector = copie;
	(*dim)++;
}

void inserareElement(int** vector, int* dim, int pozitie, int valoare) {
	if (pozitie < 0 || pozitie > *dim) {
		return;
	}
	int* copie = new int[*dim + 1];
	int j = 0;
	for (int i = 0; i < *dim + 1; i++) {
		if (i == pozitie) {
			copie[i] = valoare;
		}
		else {
			copie[i] = (*vector)[j];
			j++;
		}
	}
	delete[] * vector;
	*vector = copie;
	(*dim)++;
}

void afisareVector(int* vector, int dim) {
	cout << endl << "Vector: ";
	for (int i = 0; i < dim; i++) {
		cout << vector[i] << " ";
	}
}

int* copiereVector(int* vector, int dim) {
	int* copie = new int[dim];
	for (int i = 0; i < dim; i++) {
		copie[i] = vector[i];
	}
	return copie;
}

int main() {
	Student s = creareStudent(20, "Popescu Maria", 8.75f);
	afisareStudent(s);

	int x = 5, y = 10;
	interschimbare(&x, &y);
	cout << endl << "x = " << x << ", y = " << y;

	int dim = 3;
	int* vector = new int[dim];
	vector[0] = 1;
	vector[1] = 2;
	vector[2] = 3;
	afisareVector(vector, dim);

	adaugareElement(&vector, &dim, 4);
	afisareVector(vector, dim);

	inserareElement(&vector, &dim, 0, 100);
	afisareVector(vector, dim);

	int* copie = copiereVector(vector, dim);
	copie[0] = -1;
	cout << endl << "Copia este independenta:";
	afisareVector(copie, dim);
	afisareVector(vector, dim);

	//pointer la pointer
	int valoare = 7;
	int* p = &valoare;
	int** pp = &p;
	cout << endl << "Valoarea prin dublu pointer: " << **pp;

	//dezalocari
	delete[] vector;
	delete[] copie;
	dezalocareStudent(s);

	return 0;
}
